*This project has been created as part of the 42 curriculum by gpelmard*

#  Born2beRoot

##  Description
Born2beRoot is a project focused on System Administration. The goal was to set up a strictly configured server on a Virtual Machine (Debian) with a specific security policy.

## 🐧 OS Choice: Debian
For this project, I chose **Debian**.
* **Pros:** Extremely stable, large community support, and widely used at 42. It is lightweight and perfect for servers.
* **Cons:** Slower update cycle for "Stable" packages compared to other distributions.

This project covers:
* **Virtualization** using VirtualBox.
* **OS Installation**: Setting up Debian with LVM (Logical Volume Management).
* **Security**: Implementing a strict sudo policy, a password aging policy, and a firewall (UFW).
* **Networking**: Configuring SSH on a custom port (4242).
* **Scripting**: Creating a monitoring script in Bash that displays system info every 10 minutes.

-------------------------------------------------------------------------

##  Configuration Details

| Feature | Configuration |
| :--- | :--- |
| **OS** | Debian (64-bit) |
| **User** | `gpelmard` |
| **Hostname** | `gpelmard42` |
| **Partitioning** | LVM with encrypted volumes |
| **SSH Port** | 4242 |
| **Firewall** | UFW (Active, Port 4242 allowed) |
| **Sudo** | Strict policy with log files in `/var/log/sudo/` |

----------------------------------------------------------------------

##  Security Policy

### Password Policy
The password policy is configured in `/etc/login.defs` and `/etc/pam.d/common-password`:
* **Expiration**: Every 30 days.
* **Minimum age**: 2 days before modification.
* **Warning**: 7 days before expiration.
* **Complexity**: Minimum 10 characters, including uppercase, lowercase, and numbers.
------------------------------
### Sudo Policy
Located in `/etc/sudoers.d/`, the configuration ensures:
* Authentication is required for every command.
* A custom error message is displayed for wrong passwords.
* All sudo actions are logged in `/var/log/sudo/sudo_config` or `sudo visudo`.

-------------------------------

##  Monitoring Script
The script `monitoring.sh` is located at `/usr/local/bin/`. It uses `wall` to broadcast system information:
* Architecture & Kernel version.
* Number of physical/virtual processors.
* Current RAM & Disk usage.
* CPU load & Last boot time.
* LVM status & Active connections.
* Number of users logged in.
* Network IP & MAC addresses.
* Number of commands executed with sudo.

-----------------------------------

##  Signature
The signature of the virtual disk is stored in `signature.txt`. It ensures the VM hasn't been modified after submission.

**To verify the signature:**
```bash
shasum Born2BoRoot.vdi
```
--------------------------------------------------------------------------

### Instructions

# User & Group Management

    Create a user: sudo adduser username

    Delete a user: sudo deluser username

    Create a group: sudo addgroup groupname

    Add user to a group: sudo adduser username groupname

    Check a user's groups: groups username

    Check all users: cut -d: -f1 /etc/passwd

# Sudo Policy

    Check Sudo version: sudo --version

    View Sudoers config: sudo visudo or sudo cat /etc/sudoers.d/sudo_config

    View Sudo logs: sudo ls /var/log/sudo/ then sudo cat /var/log/sudo/sudo_config

    Check Password Policy (Expiration): sudo nano /etc/login.defs

    Check Password Policy (Complexity): sudo nano /etc/pam.d/common-password

# Network & Security (UFW & SSH)

    UFW Status: sudo ufw status numbered

    Allow a port: sudo ufw allow 8080

    Delete a rule: sudo ufw delete [number]

    Check SSH Service: sudo service ssh status

    Check SSH config (Port 4242): sudo nano /etc/ssh/sshd_config

# LVM (Logical Volume Management)

    Display Physical Volumes: sudo pvdisplay

    Display Volume Groups: sudo vgdisplay

    Display Logical Volumes: sudo lvdisplay

    Check disk partitions: lsblk (Very useful for a quick visual overview)

# Monitoring & Cron

    Run your script manually: sudo bash /usr/local/bin/monitoring.sh

    Change script frequency: sudo crontab -u root -e

        To run every minute: Change */10 * * * * to * * * * *

    Check background jobs: sudo crontab -u root -l

# System Info

    Check Hostname: hostnamectl

    Change Hostname: sudo hostnamectl set-hostname new_name

    Check OS version: cat /etc/os-release

    Check Kernel version: uname -a

    Shutdown immediately: sudo shutdown now

--------------------------------------------------------------------------

### Pros and Cons
### Debian

    Pros: Very lightweight (perfect for a VM with limited RAM), huge software repository, and very easy to configure for beginners.
	open source and community driven.

    Cons: Because it prioritizes stability, the software versions in the "Stable" branch can be quite old.

### Rocky Linux

    Pros: Exact mirror of Red Hat Enterprise Linux. If you learn Rocky, you are essentially learning the industry standard for big corporations.

    Cons: Slightly heavier and has a steeper learning curve, especially regarding SELinux configurations.

------------------------------------------------------------------
### Feature,AppArmor (Debian Default), 

# Philosophy,
"Path-based: Security is tied to the file location (e.g., /usr/bin/ssh).",

# Ease of Use,
High. Profiles are simple and human-readable.,Low.

# Learning Curve,
Gentle. Great for beginners and small servers.,Steep.

# Management,
Profiles are stored in /etc/apparmor.d/.,

# Flexibility,
"Less granular. If a file moves, the profile may break.

							VS

### SELinux (Rocky/RHEL Default)

# Philosophy,
Label-based: Security is tied to labels assigned to files/processes.
Requires deep knowledge of security contexts and policies.

# Learning Curve,
Managing labels can be complex and frustrating.

# Management,
Policies are managed via tools like semanage or setsebool.

# Flexibility,
Very granular. Security travels with the file, even if moved.

--------------------------------------------------------------------------
### UFW

UFW was created to make iptables easier to use. Instead of complex syntax, you use simple English-like commands.

    Why it's in Born2beRoot: Since we only need to manage a single port (4242), UFW is the most efficient and "uncomplicated" choice. It provides security without adding unnecessary layers of complexity.

Key Command: sudo ufw status numbered (Shows the active rules).

							VS

### firewalld

Firewalld is more advanced because it handles changes without dropping active connections. It uses "zones" (like public, home, internal) to apply different security levels depending on the network you are connected to.

    Why choose it?: It is better suited for workstations that move between different Wi-Fi networks or complex corporate servers with multiple network cards.

-----------------------------------------------------------------------
### VirtualBox

VirtualBox is the most widely used virtualization tool in the world for education and development.

    Why it's in Born2beRoot: It is the official tool supported by the 42 curriculum. It provides a stable environment for managing LVM partitions and network settings like Port Forwarding, which is essential for our SSH connection.

    Note: On older Intel Macs and Windows PCs, it is the most reliable choice.
							VS
### UTM

UTM is a newer contender that has become very popular among students using the latest MacBooks.

    Why choose it?: Unlike VirtualBox, which can be slow or buggy on M1/M2/M3 chips, UTM uses the native Apple Silicon acceleration. It can also emulate x86 systems on ARM chips, though it is slower in that mode.
-----------------------------------------------------------------------
### Ressources

Youtube : Nirmal Gope
https://www.youtube.com/watch?v=s2eM7L_etzo
Google Gemini for explanations.