This project has been created as part of the 42 curriculum by kgagliar.

# minitalk

## Description

minitalk is an IPC (Inter-Process Communication) project from the 42 curriculum. The goal is to implement a small client/server communication system using only UNIX signals — `SIGUSR1` and `SIGUSR2`. The client sends a string to the server by encoding each character bit by bit as signals, and the server reconstructs and prints each character as it receives all 8 bits.

The project enforces understanding of signals, signal handlers, bitwise operations, and process communication without sockets or pipes.

## Project Structure

```
minitalk/
├── server.c         # Signal handler and main loop — receives and reconstructs chars
├── client.c         # Encodes and sends a string bit by bit to the server
├── minitalk.h       # Header — includes, defines, and function prototypes
└── lib/libft/       # Custom C library (libft) used by both binaries
```

## How It Works

### Signal encoding

Each character is 8 bits. The client iterates from bit 7 down to bit 0 and sends one signal per bit:

- **`SIGUSR1`** → bit is `0`
- **`SIGUSR2`** → bit is `1`

A `usleep(500)` between each signal gives the server time to process each one before the next arrives.

```
Character 'A' = 0b01000001

bit 7 → SIGUSR1 (0)
bit 6 → SIGUSR2 (1)
bit 5 → SIGUSR1 (0)
bit 4 → SIGUSR1 (0)
bit 3 → SIGUSR1 (0)
bit 2 → SIGUSR1 (0)
bit 1 → SIGUSR1 (0)
bit 0 → SIGUSR2 (1)
```

After the full string is sent, the client sends a null terminator (`'\0'`) the same way, which tells the server the message is complete.

### Signal reception

The server registers `handle_signal` for both `SIGUSR1` and `SIGUSR2` using `sigaction`. On each signal:

1. The current byte is shifted left by 1 (`byte << 1`)
2. If the signal is `SIGUSR2` (bit = 1), the lowest bit is set (`byte |= 1`)
3. `bit_count` is incremented
4. When `bit_count` reaches 8, the full character is ready — it is printed, and both `byte` and `bit_count` reset to 0

The global `g_data` struct holds the byte being built and the current bit count between signal calls.

## Signals

| Signal | Meaning |
|--------|---------|
| `SIGUSR1` | Bit `0` |
| `SIGUSR2` | Bit `1` |

`sigaction` is used instead of `signal` for more reliable and portable signal handling. `sigemptyset` ensures no other signals are blocked during handling.

## Usage

Open two terminals.

**Terminal 1 — start the server:**

```bash
make
./server
```

The server prints its PID on startup:

```
Server PID: 12345
```

**Terminal 2 — send a message:**

```bash
./client 12345 "hello world"
```

The server will print the message character by character as it receives and reconstructs each byte.

## Instructions

### Compile

```bash
make
```

### Clean

```bash
make clean    # removes object files
make fclean   # removes object files and binaries
make re       # full rebuild
```

## Error Handling

- The client exits with a usage message if the argument count is not exactly 3
- `kill()` returns -1 if the PID is invalid — the process will fail silently; no explicit error handling beyond argument count is required by the subject

## Resources

- [UNIX Signals — man 7 signal](https://man7.org/linux/man-pages/man7/signal.7.html)
- [sigaction reference](https://man7.org/linux/man-pages/man2/sigaction.2.html)
- [Bitwise operations in C](https://www.geeksforgeeks.org/bitwise-operators-in-c-cpp/)
- [minitalk — 42 project guide](https://harm-smits.github.io/42docs/projects/minitalk)
