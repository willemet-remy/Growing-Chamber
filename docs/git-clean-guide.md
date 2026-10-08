# Git History Sanitation Guide (Pre-Public Release)

> [!CAUTION]
> **CRITICAL SECURITY REQUIREMENT BEFORE MAKING REPOSITORY PUBLIC**
>
> Prior commits in this repository's Git history contained plain-text credentials, including:
> - Institutional email and Wi-Fi credentials (`remy.willemet@ugent.be`) in `wifi_credentials.h`
> - Home Wi-Fi network SSIDs and WPA2 passwords (`[REDACTED_PASSWORD]`) in `wifi_hotspot.cpp` & `Mqtt ESP32/src/main.cpp`
> - Private Raspberry Pi server and MQTT passwords (`[REDACTED_PASSWORD]`, `README.md`)
>
> Simply deleting or modifying these files in a new commit **does not remove them from Git history**. Anyone viewing a public GitHub repository can browse previous commits or inspect raw blobs to retrieve them.
>
> Follow the procedure below to purge these secrets from your Git history before publishing.

---

## Recommended Method: Using `git-filter-repo`

[`git-filter-repo`](https://github.com/newren/git-filter-repo) is the officially recommended tool by the Git project for rewriting history and removing sensitive files.

### Step 1: Install `git-filter-repo`
If not already installed:
```bash
pip install git-filter-repo
```

### Step 2: Create a Local Backup Clone
Before modifying history, make a complete backup copy of your repository:
```bash
cd ..
cp -r Growing_chamber Growing_chamber_backup
cd Growing_chamber
```

### Step 3: Purge Sensitive Files from All Commits
Run `git filter-repo` specifying the sensitive files that should be erased from every past commit:

```bash
git filter-repo --invert-paths \
  --path pio_project/Controller/lib/wifi_eduroam/wifi_credentials.h \
  --path software/server/README.md \
  --path pio_project/Mqtt/Mqtt ESP32/src/main.cpp \
  --force
```

### Step 4: Scrub Specific Password Strings (Optional / Thorough)
You can also replace all occurrences of specific password strings across all files and commit messages by creating a `replace-expressions.txt` file:

```text
[REDACTED_PASSWORD]==>[REDACTED_PASSWORD]
[REDACTED_PASSWORD]==>[REDACTED_PASSWORD]
[REDACTED_PASSWORD]==>[REDACTED_PASSWORD]
[REDACTED_PASSWORD]==>[REDACTED_PASSWORD]
[REDACTED_TOKEN]==>[REDACTED_TOKEN]
```

Then run:
```bash
git filter-repo --replace-text replace-expressions.txt --force
```

### Step 5: Force Push to GitHub
After filtering, your commit hashes will change. You must force push to your remote repository:

```bash
git remote add origin https://github.com/willemet-remy/Growing-Chamber.git
git push origin --force --all
git push origin --force --tags
```

---

## Alternative Method: Fresh Public Initial Commit

If you prefer a clean start for the public release without historical clutter:

1. Create an orphan branch:
   ```bash
   git checkout --orphan public-release
   ```
2. Add all sanitized files:
   ```bash
   git add -A
   git commit -m "Initial public release: SENSE Growing Chamber Gas-Exchange Automation (PCB V2)"
   ```
3. Delete the old local `main` branch and rename `public-release` to `main`:
   ```bash
   git branch -D main
   git branch -m main
   ```
4. Force push the clean branch to GitHub:
   ```bash
   git push origin main --force
   ```
