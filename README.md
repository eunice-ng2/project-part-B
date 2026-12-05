# Reader Management

A C++ console application for registering, querying, modifying, and listing
library readers. Reader records are stored in a tab-separated text file.

## Requirements

- A C++17-compatible compiler, such as `g++`

On Debian or Ubuntu, install the compiler with:

```sh
sudo apt update
sudo apt install g++
```

## Build

Run this command from the project directory:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o readers
```

## Run

```sh
./readers
```

Use the menu to register a reader, query a reader by ID, modify a reader's
contact information or address, list all readers, or save/load the data file.

The program reads `readers.tsv` when it starts and saves data when you select
the save option or exit. The tab-separated file is created in the current
working directory; tabs and line breaks inside fields are escaped. Existing
`readers.json` files are not imported automatically.
Do not publish a data file containing real reader contact details or addresses.
