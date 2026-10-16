#!/usr/bin/env python3
"""Exercise parsing, projection and the bundled XPM reader without an X server."""

import argparse
import os
from pathlib import Path
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
SCENE_HARNESS = r'''
#ifdef BONUS
# include "cub3d_bonus.h"
#else
# include "cub3d.h"
# define TEX_COUNT 4
#endif
#include <stdio.h>
#include <string.h>

int __wrap_mlx_put_image_to_window(void *m, void *w, void *i, int x, int y)
{
    (void)m; (void)w; (void)i; (void)x; (void)y;
    return 0;
}

static void image_init(t_img *img, int width, int height, unsigned color)
{
    img->w = width; img->h = height;
    img->bpp = 32; img->line_len = width * 4;
    img->addr = calloc((size_t)width * height, 4);
    if (!img->addr) exit(90);
    for (int i = 0; i < width * height; i++)
        ((unsigned *)img->addr)[i] = color;
}

int main(int argc, char **argv)
{
    t_game g;
    ft_bzero(&g, sizeof(g));
    if (argc < 2) return 90;
    parse_scene(&g, argv[1]);
    if (argc > 2) {
        image_init(&g.frame, WIN_W, WIN_H, 0);
        for (int i = 0; i < TEX_COUNT; i++)
            image_init(&g.tex[i], 3, 5, 0x111111U * (i + 1));
#ifdef BONUS
        if (!strcmp(argv[2], "open")) toggle_door(&g);
        if (!strcmp(argv[2], "far_open")) g.map.grid[1][800] = CH_DOOR_OPEN;
#endif
        if (!strcmp(argv[2], "near")) {
            g.player.posy = 1.0 + 1e-10;
            set_player_dir(&g.player, 'N');
        }
        render_frame(&g);
        printf("center=%06x\n", tex_pixel(&g.frame, WIN_W/2, WIN_H/2));
        free(g.frame.addr);
        for (int i = 0; i < TEX_COUNT; i++) free(g.tex[i].addr);
    }
    printf("ACCEPT floor=%06x ceil=%06x\n", g.cfg.floor_color, g.cfg.ceil_color);
    free_game(&g);
    return 0;
}
'''

# Only image allocation/destruction is replaced. The XPM parser and bounded
# search routines are the actual vendor sources, compiled with UBSan below.
XPM_HARNESS = r'''
#include "mlx_int.h"
void *mlx_xpm_file_to_image(t_xvar *, char *, int *, int *);
static int live_images;

void *mlx_new_image(t_xvar *xvar, int w, int h)
{
    t_img *img = calloc(1, sizeof(*img));
    (void)xvar;
    if (!img) exit(90);
    img->image = calloc(1, sizeof(*img->image));
    img->data = calloc((size_t)w * h, 4);
    if (!img->image || !img->data) exit(90);
    img->width = w; img->height = h;
    img->bpp = 32; img->size_line = w * 4;
    live_images++;
    return img;
}

int mlx_destroy_image(t_xvar *xvar, t_img *img)
{
    (void)xvar;
    free(img->image); free(img->data); free(img);
    live_images--;
    return 0;
}

int main(int argc, char **argv)
{
    int w, h;
    t_img *img;
    if (argc != 2) return 90;
    img = mlx_xpm_file_to_image(NULL, argv[1], &w, &h);
    if (!img) {
        if (live_images) return 91;
        fputs("Error\ninvalid XPM\n", stderr);
        return 1;
    }
    printf("ACCEPT %dx%d first=%06x\n", w, h, *(unsigned *)img->data);
    mlx_destroy_image(NULL, img);
    return live_images ? 91 : 0;
}
'''


def build_harnesses(work):
    flags = ["-g", "-O1", "-fno-omit-frame-pointer",
             "-fsanitize=undefined,float-cast-overflow",
             "-fsanitize-undefined-trap-on-error"]
    scene = work / "scene.c"
    scene.write_text(SCENE_HARNESS)
    for variant, directory in [("mandatory", "srcs"), ("bonus", "srcs_bonus")]:
        sources = sorted(p for p in (ROOT / directory).rglob("*.c")
                         if p.name not in ("main.c", "main_bonus.c"))
        command = ["cc", "-std=c17", "-Wall", "-Wextra", "-Werror", *flags,
                   "-Iincludes", "-Ilibft", "-Iminilibx"]
        if variant == "bonus":
            command.append("-DBONUS")
        command += [str(scene), *map(str, sources), "libft/libft.a",
                    "minilibx/libmlx.a", "-lXext", "-lX11", "-lm",
                    "-Wl,--wrap=mlx_put_image_to_window", "-o", str(work / variant)]
        subprocess.run(command, cwd=ROOT, check=True)
    xpm = work / "xpm.c"
    xpm.write_text(XPM_HARNESS)
    subprocess.run(["cc", *flags, "-Iminilibx", str(xpm), "minilibx/mlx_xpm.c",
                    "minilibx/mlx_int_str_to_wordtab.c", "minilibx/mlx_rgb.c",
                    "-o", str(work / "xpm")], cwd=ROOT, check=True)


class Checks:
    def __init__(self, work, valgrind):
        self.work = work
        self.valgrind = valgrind
        self.total = 0
        self.failed = []

    def run(self, name, command, valid, contains=None, memory=False):
        self.total += 1
        if self.valgrind and memory:
            command = ["valgrind", "--quiet", "--vgdb=no", "--leak-check=full",
                       "--show-leak-kinds=all", "--errors-for-leak-kinds=all",
                       "--error-exitcode=99", *command]
        try:
            result = subprocess.run(command, cwd=ROOT, env={**os.environ, "DISPLAY": ""},
                                    text=True, capture_output=True, timeout=30)
            expected = 0 if valid else 1
            good = result.returncode == expected
            if not valid:
                good = good and result.stderr.startswith("Error\n")
            if contains:
                good = good and contains in result.stdout
            if good:
                return
            detail = f"exit={result.returncode}\n{result.stdout}{result.stderr}"
        except subprocess.TimeoutExpired:
            detail = "timed out"
        self.failed.append(name)
        print(f"FAIL {name}: {detail}", flush=True)

    def scene(self, name, data, valid, variant="mandatory", action=None, memory=False):
        path = self.work / (name + ".cub")
        path.write_text(data)
        command = [str(self.work / variant), str(path)]
        if action:
            command.append(action)
        self.run(name, command, valid, "ACCEPT" if valid else None, memory)

    def xpm(self, name, data, valid, memory=False):
        path = self.work / (name + ".xpm")
        path.write_bytes(data.encode() if isinstance(data, str) else data)
        self.run(name, [str(self.work / "xpm"), str(path)], valid,
                 "first=ff0000" if valid else None, memory)


def scene_checks(check):
    textures = "".join(f"{key} ./textures/{name}.xpm\n" for key, name in
                       [("NO", "north"), ("SO", "south"), ("WE", "west"), ("EA", "east")])
    doors = "DO ./textures/door.xpm\nOD ./textures/door_open.xpm\n"
    colors = "F 220,100,0\nC 30,30,80\n"
    grid = "11111\n1N001\n10001\n11111\n"
    for variant in ("mandatory", "bonus"):
        header = textures + (doors if variant == "bonus" else "") + colors + "\n"
        prefix = variant + "_"
        for orientation in "NSEW":
            check.scene(prefix + orientation, header + grid.replace("N", orientation),
                        True, variant, "render", memory=orientation == "N")
        for value in ("1,,2,3", "1,2,,3", "1,,,2,,,3", ",1,2,3", "1,2,3,",
                      "256,2,3", "-1,2,3", "1,2", "1,2,3,4", "1, ,3", "a,2,3"):
            for key in ("F", "C"):
                old = "220,100,0" if key == "F" else "30,30,80"
                check.scene(prefix + key + value, header.replace(old, value) + grid,
                            False, variant, memory=value == "1,,2,3")
        for separator in ("\n", " \t \n"):
            check.scene(prefix + "blank_" + str(len(separator)),
                        header + "111\n1N1\n111\n" + separator + "111\n101\n111\n",
                        False, variant)
        for name, bad in [("open", "10111\n1N001\n11111\n"),
                          ("void", "11111\n1N 01\n11111\n"),
                          ("duplicate_player", grid.replace("10001", "1S001")),
                          ("no_player", grid.replace("N", "0"))]:
            check.scene(prefix + name, header + bad, False, variant)
        check.scene(prefix + "trailing_blanks", header + grid + "\n  \n", True, variant)
        check.scene(prefix + "no_newline", header + grid.rstrip("\n"), True, variant)
        check.scene(prefix + "spaced_rgb", header.replace("220,100,0", " 0 , 255 , 7 ")
                    + grid, True, variant)
        check.scene(prefix + "reordered", "\n\n".join(reversed(header.splitlines()))
                    + "\n\n" + grid, True, variant)
        check.scene(prefix + "near_wall", header + grid, True, variant, "near")
        corridor = "1" * 1000 + "\n1E" + "0" * 997 + "1\n" + "1" * 1000 + "\n"
        check.scene(prefix + "long_corridor", header + corridor, True, variant,
                    "render", memory=True)
        if variant == "bonus":
            check.scene("outer_door", header + "1D1\n1N1\n111\n", False, variant,
                        "open", memory=True)
            check.scene("inner_door", header + "11111\n1ED01\n11111\n", True,
                        variant, "open", memory=True)
            lines = corridor.splitlines()
            lines[1] = lines[1][:800] + "D" + lines[1][801:]
            check.scene("far_open_door", header + "\n".join(lines), True, variant,
                        "far_open")
    for path in sorted((ROOT / "maps/bad").glob("*.cub")):
        check.run(path.name, [str(ROOT / "cub3D"), str(path)], False)
    for path in sorted((ROOT / "maps").glob("*.cub")):
        variant = "mandatory" if path.name == "test.cub" else "bonus"
        check.run(path.name, [str(check.work / variant), str(path), "render"], True)
    for binary in ("cub3D", "cub3D_bonus"):
        for args in ([], ["bad.txt"], ["missing.cub"], ["maps/test.cub", "extra"]):
            check.run(binary + str(args), [str(ROOT / binary), *args], False)


def xpm_checks(check):
    def xpm(*entries):
        return "/* XPM */\nstatic char *image[] = {\n" + ",\n".join(
            '"' + entry + '"' for entry in entries) + "\n};\n"

    good = xpm("2 1 1 1", "a c #FF0000", "aa")
    check.xpm("valid_xpm", good, True, memory=True)
    check.xpm("named_color", xpm("1 1 1 1", "a c red", "a"), True)
    for cpp in (2, 3, 4):
        symbol = "a" * cpp
        check.xpm("cpp_" + str(cpp), xpm(f"1 1 1 {cpp}", symbol + " c #FF0000",
                                        symbol), True)
    check.xpm("last_comment", good + "// no final newline", True)
    check.xpm("quoted_comment", xpm("1 1 1 2", "/* c #FF0000", "/*"), True)
    malformed = {
        "empty_xpm": "",
        "truncated_header": xpm("1"),
        "missing_header_fields": xpm("1 1 1"),
        "negative_size": xpm("-1 1 1 1", "a c #FF0000", "a"),
        "zero_size": xpm("0 1 1 1", "a c #FF0000", "a"),
        "header_overflow": xpm("999999999999999999999 1 1 1"),
        "allocation_overflow": xpm("65535 65535 1 1"),
        "huge_palette": xpm("1 1 2147483647 1"),
        "invalid_cpp": xpm("1 1 1 -1", "a c #FF0000", "a"),
        "oversized_cpp": xpm("1 1 1 5", "aaaaa c #FF0000", "aaaaa"),
        "missing_color": xpm("1 1 1 1", "a c", "a"),
        "no_color_key": xpm("1 1 1 1", "a red", "a"),
        "short_color_symbol": xpm("1 1 1 4", "a", "aaaa"),
        "short_row": xpm("2 1 1 1", "a c #FF0000", "a"),
        "missing_row": xpm("1 1 1 1", "a c #FF0000"),
        "missing_palette": xpm("1 1 2 1", "a c #FF0000"),
        "undefined_symbol": xpm("1 1 1 1", "a c #FF0000", "b"),
        "duplicate_symbol": xpm("1 1 2 1", "a c #FF0000", "a c #000000", "a"),
        "undefined_long_symbol": xpm("1 1 1 3", "aaa c #FF0000", "bbb"),
        "duplicate_long_symbol": xpm("1 1 2 3", "aaa c #FF0000", "aaa c red", "aaa"),
        "unterminated_comment": good + "/*",
        "unterminated_string": good.split('"aa"')[0] + '"a',
        "page_boundary": b"x" * 4096,
        "page_boundary_quote": b"x" * 4095 + b'"',
        "page_boundary_comment": b"x" * 4094 + b"/*",
    }
    for name, contents in malformed.items():
        check.xpm(name, contents, False,
                  memory=name in ("truncated_header", "short_row", "missing_row",
                                  "undefined_symbol", "unterminated_comment"))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--valgrind", action="store_true",
                        help="also check allocations on representative success/error paths")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="cub3d-regression-") as directory:
        work = Path(directory)
        build_harnesses(work)
        checks = Checks(work, args.valgrind)
        scene_checks(checks)
        xpm_checks(checks)
        print(f"{checks.total - len(checks.failed)}/{checks.total} checks passed")
        return bool(checks.failed)


if __name__ == "__main__":
    raise SystemExit(main())
