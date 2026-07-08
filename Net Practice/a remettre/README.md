*This project has been created as part of the 42 curriculum by gpelmard.*

# NetPractice

## Description

NetPractice is a 42 networking project focused on the basics of TCP/IP addressing.

The goal is to configure small simulated networks so that hosts, routers, switches and the Internet node can communicate correctly. Each level contains a broken network diagram with editable IP addresses, subnet masks, routes and gateways. The project is completed by solving the 10 levels and exporting one configuration file per level.

This repository contains the exported configuration files:

```txt
level1.json
level2.json
level3.json
level4.json
level5.json
level6.json
level7.json
level8.json
level9.json
level10.json
```

## Instructions

To run the training interface, extract the NetPractice archive and launch the provided script:

```sh
cd net_practice.1.9/net_practice
./run.sh
```

If the script does not work, a local web server can be started manually:

```sh
cd net_practice.1.9/net_practice
python3 -m http.server 49242
```

Then open this URL in a browser:

```txt
http://localhost:49242
```

In the interface:

1. Enter the 42 login `gpelmard`.
2. Solve each level by editing the available fields.
3. Click `Check again` to validate the configuration.
4. Click `Get my config` before moving to the next level.
5. Place the exported files at the root of the Git repository.

Submission requires exactly 10 exported configuration files, one per level, placed at the repository root and named:

```txt
level1.json
level2.json
level3.json
level4.json
level5.json
level6.json
level7.json
level8.json
level9.json
level10.json
```

The file names must not contain browser suffixes such as `(1)` or `(2)`.

## Verification

The JSON files can be checked with:

```sh
jq -e . level1.json level2.json level3.json level4.json level5.json level6.json level7.json level8.json level9.json level10.json
```

During peer evaluation, three random levels must be solved again in a limited amount of time. External tools are not allowed during evaluation, except a simple calculator such as `bc`.

## Resources

Main resources used for this project:

- The official NetPractice subject.
- The NetPractice training interface and its logs.
- RFC 791, Internet Protocol.
- RFC 950, Internet Standard Subnetting Procedure.
- RFC 1122, Requirements for Internet Hosts.
- Cisco and other networking lessons about IP addressing and subnetting.
- Introductory resources about default gateways, routing tables, routers, switches and OSI layers.

Main networking concepts studied:

- IP addresses and private/public ranges.
- Subnet masks and CIDR notation.
- Network and broadcast addresses.
- Default routes and gateways.
- Routing between multiple networks.
- The role of routers and switches.
- Basic OSI model concepts.

AI assistance was used to review the subject requirements, draft this README, check the JSON file names and syntax, and verify that the exported configurations match the login `gpelmard`. The networking choices and final submitted files remain the responsibility of the student.
