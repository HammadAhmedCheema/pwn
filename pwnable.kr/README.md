# get_pwnable_files

This script automates the process of downloading all readable files from `pwnable.kr` challenge user's home directory. It uses `sshpass`, `ssh`, and `scp` to find and download files.

## Prerequisites

You need `sshpass` installed on your system.
```bash
sudo apt-get install sshpass
```

## Usage

```bash
./get_pwnable_files <username> <password>
```

**Example:**
```bash
./get_pwnable_files coin1 guest
```

## Installation (Global Access)

To make this script executable by all users and accessible from anywhere in your terminal, follow these steps:

1. **Grant Execution Permissions**
   Give read and execute permissions to all users (and write permission to the owner):
   ```bash
   chmod 755 get_pwnable_files
   ```

2. **Move to System Path**
   Move the script to `/usr/bin` so it can be run from any directory:
   ```bash
   sudo mv get_pwnable_files /usr/bin/
   ```

3. **Run from Anywhere**
   Now you can simply type the command from any folder:
   ```bash
   get_pwnable_files <username> <password>
   ```
