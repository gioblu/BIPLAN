## BIPLAN syntax highlighting for nano

| File | Highlights |
|------|------------|
| `biplan.nanorc` | BIPLAN source files (`.biplan`) |
| `bip.nanorc` | BIP bytecode files (`.bip`) |

## Requirements

GNU nano 2.0 or later with syntax-highlighting support. The default build
on Debian, Ubuntu, Fedora, Arch and most other distributions work well. Check with:

```sh
nano --version
```

## Per-user installation (no root)

From this directory (`BIPLAN/src/utils/nano`):

```sh
mkdir -p ~/.nano
cp biplan.nanorc bip.nanorc ~/.nano/
echo 'include "~/.nano/*.nanorc"' >> ~/.nanorc
```

The `include` line is added to your personal nano config (`~/.nanorc`,
created if missing). Nano ≥ 4.0 also accepts `~/.config/nano/nanorc`.

## System-wide installation (root)

Most distributions already load every syntax file in `/usr/share/nano/`.
Check whether this line exists and is **not** commented out:

```sh
grep '/usr/share/nano' /etc/nanorc
```

If you see `include "/usr/share/nano/*.nanorc"`, just copy the files:

```sh
sudo cp biplan.nanorc bip.nanorc /usr/share/nano/
```

Otherwise, add explicit includes:

```sh
echo 'include "/usr/share/nano/biplan.nanorc"' | sudo tee -a /etc/nanorc
echo 'include "/usr/share/nano/bip.nanorc"'    | sudo tee -a /etc/nanorc
```

Pick **one** option, not both, duplicate definitions can shadow each other.

## Verify

Open a file; no restart or reload command is needed:

```sh
nano test.biplan
nano test.bip
```

Keywords, variables and strings should be coloured. To force a syntax
regardless of the file's name or extension:

```sh
nano -Y biplan somefile.txt
nano -Y bip    somefile.txt
```

## Uninstall

Per-user:

```sh
rm ~/.nano/biplan.nanorc ~/.nano/bip.nanorc
```

then remove the `include` line from `~/.nanorc`.

System-wide:

```sh
sudo rm /usr/share/nano/biplan.nanorc /usr/share/nano/bip.nanorc
```

then remove any explicit `include` lines from `/etc/nanorc`.