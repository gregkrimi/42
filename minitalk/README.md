*This project has been created as part of the 42 curriculum by gpelmard.*

# minitalk

## Description
`minitalk` is an project where two programs communicate only with UNIX signals.
The goal is to send a string from a client process to a server process, bit by bit, with reliable synchronization.
The server prints its PID, receives the message, reconstructs each char, and writes it to stdout.

Current implementation includes:
- one active client at a time
- ACK-based transmission for each bit (`SIGUSR1`)
- end-of-message confirmation (`SIGUSR2`)
- FIFO queue for additional clients (capacity `QSIZE = 64`) (not sure if that work !)

## Instructions

### Prerequisites
- Unix-like environment (Linux/macOS)
- `cc`, `make`
- POSIX signals (`SIGUSR1`, `SIGUSR2`, `sigaction`, `kill`)

### Build
```bash
make
```

This builds:
- `server`
- `client`

### Run
1. Start server in terminal A:
```bash
./server
```
The server prints its PID, for example: `Server PID = 12345`.

2. Send a message in terminal B:
```bash
./client 12345 "Hello from minitalk"
```

3. Expected behavior:
- server prints the received message
- client prints `ok!` when end-of-message ACK is received

### Clean
```bash
make clean
make fclean
make re
```

## Algorithm: Selected Approach and Justification

### Protocol overview
1. Handshake:
- client sends `SIGUSR1` to announce itself
- if server is idle, it stores client PID and sends `SIGUSR1` ACK
- if server is busy, the PID is queued (FIFO) unless already queued

2. Bit encoding:
- each character is sent from MSB to LSB (bit 7 -> bit 0)
- bit `0` -> `SIGUSR1`
- bit `1` -> `SIGUSR2`

3. Per-bit reliability:
- after each sent bit, client waits for server ACK (`SIGUSR1`) before sending next bit
- client uses `volatile sig_atomic_t g_server` to synchronize with signal handler
- client checks server liveness with `kill(server_pid, 0)` while waiting

4. Byte reconstruction on server:
- on each signal from active client:
  - left shift current byte
  - OR with `1` if signal is `SIGUSR2`
- after 8 bits, server has one full character

5. End of message:
- client sends `'\0'` terminator
- server detects `'\0'`, prints newline, sends `SIGUSR2` completion ACK
- server then switches to next queued client, if any


## Project Structure
- `server.c`: signal receiver, byte reconstruction, queue scheduling
- `client.c`: bit sender, ACK waiting, handshake
- `util.c`: signal setup helper + queue helpers
- `minitalk.h`: shared types, constants, prototypes
- `ft_printf/`: local printf/libft dependency used by server output

## Resources
- 42 subject: `minitalk` project statement
- `man 7 signal`
- `man 2 sigaction`
- `man 2 kill`
- `man 2 pause`
- `man 3 usleep`

### AI usage
AI assistance was used for:
- drafting and structuring documentation (`README.md`)
- reviewing wording and clarity of protocol explanation
- discussing edge-case handling ideas (PID validation, ACK flow, queue behavior)

All final code and protocol decisions were manually reviewed and validated in the project.
