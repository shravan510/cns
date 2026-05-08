# Assignment 11: Intrusion Detection System (IDS) Demonstration using Snort

This assignment is a hands-on cybersecurity administration lab. You do not need to compile code. Follow these step-by-step instructions to demonstrate an IDS implementation.

## Step-by-Step Guide

### Step 1: Setup WSL and Install Snort
1. Open your WSL Ubuntu terminal (Windows Subsystem for Linux).
2. Update packages and install Snort:
   ```bash
   sudo apt-get update
   sudo apt-get install snort -y
   ```
3. During installation, it might ask for your local network range. In WSL, your IP is likely on a `172.x.x.x` subnet. You can verify this using the `ip a` command and look for your `eth0` interface inet address (e.g., `172.20.0.0/20`).

### Step 2: Configure Snort
1. Open the Snort configuration file: `sudo nano /etc/snort/snort.conf`
2. Search for the line `ipvar HOME_NET any` and change `any` to your WSL subnet (e.g., `172.16.0.0/12` or whatever `ip a` showed).
3. Save and close the file (`Ctrl + O`, `Enter`, `Ctrl + X`).

### Step 3: Write Custom IDS Rules
1. Open the local rules file to write your own threat detection signature:
   ```bash
   sudo nano /etc/snort/rules/local.rules
   ```
2. Add a basic rule to detect ICMP (ping) requests. Append this line at the bottom:
   ```text
   alert icmp any any -> $HOME_NET any (msg:"ICMP Ping Detected"; sid:1000001; rev:1;)
   ```
3. Save and exit the editor.

### Step 4: Run Snort in IDS Mode
1. Check your WSL network interface name by running `ip a` (usually it will be `eth0`).
2. Run Snort to start monitoring your network interface:
   ```bash
   sudo snort -A console -q -c /etc/snort/snort.conf -i eth0
   ```
3. Snort is now actively listening to incoming traffic based on your configured rules.

### Step 5: Test the IDS from Windows
1. Open a regular Windows Command Prompt or PowerShell.
2. Send a ping request to your WSL IP address (the `eth0` inet address you found from `ip a`):
   ```cmd
   ping <WSL_IP_Address>
   ```
2. Look at the Snort console! You should see alert logs indicating `[**] [1:1000001:1] ICMP Ping Detected [**]` streaming down.

### Step 6: Stop and Document
1. Press `Ctrl + C` in the Snort terminal to stop the software. 
2. Take a screenshot of the alerts triggered on the console for your presentation/report. Let your instructor know that customized packet signatures successfully interrupted and alerted network behaviors.
