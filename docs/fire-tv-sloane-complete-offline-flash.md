# Fire TV 2 (Sloane) — Complete Offline Flash Procedure

> **This procedure begins at home, after all library/internet preparation is complete.**
> Everything below is performed offline. Do not download, copy, extract, or prepare
> anything else before starting this document.

This guide covers the entire remaining job: open the Fire TV, enter BootROM with the
DAT0-to-GND short, install the Amonet unlock and TWRP, format and wipe the required
partitions, install LineageOS 12.1, and complete the first boot.

## Exact device and prepared files

- Device: Amazon Fire TV 2 (2015), model `DV83YW`
- Codename: `sloane` / `AFTVS`
- Observed firmware: Fire OS 5.2.9.5, build 686800820
- Host: Steam Deck booted into the already-written FireISO 2.0.0 USB
- Offline-kit drive: `blAIne-476GB-SAM`
- FireISO kit path previously observed:
  `/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit`
- Amonet directory:
  `/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/amonet-v1.1/amonet`
- ROM:
  `/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/lineage-12.1-20200413-UNOFFICIAL-sloane.zip`

The kit, release payloads, ROM, stock firmware file, FireISO image, and offline XDA
reference were prepared and verified before this procedure. The stock firmware file is
not flashed during this installation.

## Do not improvise

- This guide is only for the Fire TV 2 named `sloane`. Do not use it on a Fire Stick,
  Fire tablet, or another Fire TV generation.
- Use only the saved full-resolution Sloane board image to identify DAT0 and GND. Do not
  guess from a different device's diagram.
- Do not run `step-1.sh`, `step-2.sh`, or `bootrom-step-minimal.sh`. Fire OS 5.2.9.5
  requires the full hardware BootROM path used below.
- Do not run `return-to-stock.sh` and do not flash the saved Amazon `.bin` as part of
  this procedure.
- Never disconnect power or USB while an Amonet or TWRP write is in progress.
- Never short any point except the documented Sloane DAT0 point to the documented GND
  point.
- Do not reboot after wiping `system` until the LineageOS installation succeeds.

## Hardware needed at home

- Fire TV 2 and its original power supply
- TV/monitor and HDMI cable
- Steam Deck and dock
- Prepared FireISO USB
- Prepared `blAIne-476GB-SAM` drive
- USB A-to-A **data** cable
- Keyboard and mouse for the Steam Deck
- Nonconductive opening tools
- Fine conductive tweezers or another precise contact tool for the temporary short
- The saved Sloane DAT0/GND image in the offline kit

## Part 1 — Open the Fire TV and arrange the equipment

1. Disconnect the Fire TV from wall power.
2. Disconnect the A-to-A cable from the Fire TV.
3. Open the Fire TV carefully and expose the motherboard as shown in the saved Sloane
   reference. Flip or position the board exactly as required to reach the documented
   DAT0 and GND contacts.
4. Connect HDMI from the Fire TV to the TV/monitor.
5. Keep the original Fire TV power supply unplugged.
6. Keep the Fire TV end of the A-to-A cable disconnected.
7. Boot the Steam Deck from the prepared FireISO USB.
8. Connect the SAM drive, keyboard, mouse, and host end of the A-to-A cable to the Steam
   Deck dock.
9. Open a terminal in FireISO.

## Part 2 — Enter the prepared Amonet directory

FireISO previously mounted the SAM drive under `/run/media/root`. Enter the exact
prepared directory:

```bash
KIT="/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit"
AMONET="$KIT/amonet-v1.1/amonet"
ROM="$KIT/lineage-12.1-20200413-UNOFFICIAL-sloane.zip"

cd "$AMONET"
test -f ./bootrom-step.sh &&
test -f ./fastboot-step.sh &&
test -f ./bin/twrp.img &&
test -f "$ROM" &&
echo "Offline flash files found"
```

Do not continue unless the final line says:

```text
Offline flash files found
```

If the SAM drive mounted at a different path, use `findmnt` to read its current mount
path and replace only the `/run/media/root/blAIne-476GB-SAM` portion of `KIT`. Do not
change the directory or filenames below it.

Confirm that the terminal is running as root:

```bash
id
```

The output must include `uid=0(root)`. Then stop ModemManager if it is present:

```bash
systemctl stop ModemManager 2>/dev/null || true
```

## Part 3 — Run the hardware BootROM unlock

At the start of this part:

- Fire TV wall power is disconnected.
- Fire TV end of the A-to-A cable is disconnected.
- HDMI is connected.
- The motherboard is exposed and the exact Sloane DAT0 and GND points are visible.

1. In the FireISO terminal, from the prepared Amonet directory, run:

   ```bash
   ./bootrom-step.sh
   ```

2. Wait. Do not connect the Fire TV yet. Continue only when the script displays:

   ```text
   Waiting for bootrom
   ```

3. Connect the A-to-A data cable to the Fire TV.
4. Place the conductive tool so it bridges only the documented Sloane DAT0 contact to
   the documented GND contact.
5. Keep that bridge in place and connect the Fire TV's original power supply.
6. Watch the terminal. When the script explicitly tells you to remove the short:

   - remove the conductive tool completely;
   - confirm that DAT0 is no longer touching GND;
   - press Enter once.

7. Keep power, HDMI, and USB connected. Wait for `bootrom-step.sh` to finish.

The correct BootROM USB identity is:

```text
0e8d:0003  MediaTek Boot ROM
```

Some tools describe the same ID as:

```text
0e8d:0003  MediaTek Inc. MT6227 phone
```

If the terminal or `lsusb` instead shows:

```text
0e8d:2000  MediaTek Preloader
```

the short did not produce BootROM mode. Do **not** run `fastboot-step.sh`. Disconnect
Fire TV wall power and the A-to-A cable, then repeat Part 3 from step 1. If detection is
unreliable, use a USB 2.0 port on the dock if one is available.

When the BootROM script succeeds, the Fire TV should enter hacked fastboot. The Sloane
guide describes a static white Amazon logo with a blinking white LED at this stage.

## Part 4 — Install and boot TWRP

TWRP on Sloane exposes USB ADB only briefly unless its USB property is set. Prepare the
ADB command before rebooting into TWRP.

1. Open a second FireISO terminal.
2. In the second terminal, run this exact command and leave it waiting:

   ```bash
   adb wait-for-recovery && adb shell setprop twrp.usb.mode 0
   ```

3. Return to the first terminal. Confirm it is still in the Amonet directory:

   ```bash
   cd "$AMONET"
   ```

4. Run:

   ```bash
   ./fastboot-step.sh
   ```

5. The script displays `Press Enter to Continue...`. Press Enter once.
6. Do not disconnect anything. The script flashes `twrp.img` to `recovery_x`, writes
   the recovery boot request to `MISC`, and reboots the Fire TV into TWRP.
7. Wait for the command in the second terminal to finish without an error.
8. In the second terminal, verify the recovery connection:

   ```bash
   adb devices
   ```

One device must be listed as `recovery` or `device`. It must not say `unauthorized`.

If TWRP displays a prompt asking whether to allow modifications, allow modifications.
The rest of this guide uses ADB and does not require navigating TWRP with a mouse.

## Part 5 — Format and wipe the required partitions in TWRP

These commands erase the Fire TV's existing user data and operating system. They are
required for the clean LineageOS installation.

Run the following commands in the second FireISO terminal, one at a time. Wait for each
command to complete successfully before running the next:

```bash
adb shell twrp format data
adb shell twrp wipe system
adb shell twrp wipe cache
adb shell twrp wipe dalvik
```

The LineageOS Sloane installation instructions require wiping data, system, and cache.
`format data` performs the required data format; the Dalvik wipe removes the old runtime
cache as an additional clean-install step.

Do not reboot now. There is no bootable operating system after `system` is wiped.

## Part 6 — Copy and install LineageOS 12.1

Keep the same second terminal open. Re-establish the variables if it does not already
have them:

```bash
KIT="/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit"
ROM="$KIT/lineage-12.1-20200413-UNOFFICIAL-sloane.zip"
```

Mount the newly formatted data partition and create its internal-storage directory:

```bash
adb shell twrp mount /data
adb shell mkdir -p /data/media/0
```

Copy the verified LineageOS ZIP from the SAM drive into the Fire TV:

```bash
adb push "$ROM" /data/media/0/lineage-12.1-20200413-UNOFFICIAL-sloane.zip
```

Wait until `adb push` reports completion. Then install it:

```bash
adb shell twrp install /data/media/0/lineage-12.1-20200413-UNOFFICIAL-sloane.zip
```

Do not continue unless TWRP reports that the ZIP installed successfully. If the install
reports an error, remain in TWRP and use the failure section below. Do not reboot into
an empty or partially written system.

The prepared kit contains the verified LineageOS ROM, not a separately verified GApps
package. LineageOS can boot without GApps. Do not add or flash an unverified GApps ZIP
during this offline procedure.

## Part 7 — Clear the new caches and boot LineageOS

After the ROM installation succeeds, run:

```bash
adb shell twrp wipe cache
adb shell twrp wipe dalvik
adb shell twrp reboot
```

The Fire TV should leave TWRP and boot LineageOS. Keep HDMI and the original power supply
connected. The first boot can remain on the boot animation for several minutes while
Android builds its data and caches. Allow up to 15 minutes before treating the first
boot as failed; do not interrupt it merely because it is slower than a normal boot.

When the LineageOS setup screen appears, the custom OS flash is complete. If the Fire TV
remote is not connected, hold its **Home** button for about 10 seconds to place it into
pairing mode. A USB keyboard can also be connected after the host A-to-A cable is no
longer needed.

## Failure and recovery paths

### `bootrom-step.sh` remains at `Waiting for bootrom`

- Confirm Fire TV wall power was disconnected before the attempt.
- Disconnect wall power and USB.
- Recheck the saved Sloane image and exact DAT0/GND contacts.
- Repeat Part 3. Do not move the short to another point.

### USB shows `0e8d:2000`

This is preloader mode, not BootROM mode. Disconnect wall power and USB and repeat the
DAT0-to-GND entry sequence. Do not proceed to `fastboot-step.sh`.

### Amonet explicitly reports a corrupt GPT

Only if Amonet itself reports a GPT problem, remain in the prepared Amonet directory and
run:

```bash
./gpt-fix.sh
```

Do not run `gpt-fix.sh` as a routine step. After it succeeds, restart the BootROM sequence
from Part 3.

### TWRP freezes but ADB still works

Do not unplug the Fire TV while recovery is active. Restart the recovery process with:

```bash
adb shell killall recovery
adb wait-for-recovery && adb shell setprop twrp.usb.mode 0
```

Then verify `adb devices` before resuming the interrupted TWRP step.

### The LineageOS ZIP fails to install

Do not reboot. Keep TWRP running and check that the complete file is present:

```bash
adb shell ls -lh /data/media/0/lineage-12.1-20200413-UNOFFICIAL-sloane.zip
```

If the file is missing or `adb push` did not complete, mount `/data`, push the same
verified ZIP again, and rerun the `twrp install` command. If TWRP reports an assertion,
partition, or ZIP-integrity error, stop without rebooting and record the exact message;
do not flash the stock `.bin` or another device's ROM as a substitute.

### LineageOS does not reach setup after 15 minutes

1. Give the first boot a full 15 minutes.
2. If it remains at the same logo or repeatedly restarts, force recovery using the
   prepared Amonet tools:

   - keep the A-to-A cable connected to the Steam Deck;
   - disconnect Fire TV wall power;
   - in FireISO, enter the Amonet directory and run `./boot-recovery.sh`;
   - reconnect the original Fire TV power supply while the script waits;
   - start the ADB recovery keeper again:

     ```bash
     adb wait-for-recovery && adb shell setprop twrp.usb.mode 0
     ```

3. Once `adb devices` shows recovery, repeat Parts 5 through 7 using the same verified
   LineageOS ZIP.
4. If `boot-recovery.sh` cannot reach recovery, run `./boot-fastboot.sh` during a power
   cycle and then rerun `./fastboot-step.sh`. If neither handshake path responds, return
   to the full hardware BootROM sequence in Part 3.

## Completion checklist

The flash is complete only when all of the following are true:

- `bootrom-step.sh` completed in true BootROM mode (`0e8d:0003`).
- `fastboot-step.sh` installed and booted TWRP.
- TWRP ADB remained available.
- Data was formatted and system, cache, and Dalvik were wiped.
- `lineage-12.1-20200413-UNOFFICIAL-sloane.zip` installed successfully.
- Cache and Dalvik were wiped after installation.
- The Fire TV rebooted and reached the LineageOS setup screen.

## Sources used to validate this offline sequence

- Sloane unlock, root, TWRP, and unbrick thread:
  <https://xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331/>
- Amonet Sloane implementation:
  <https://github.com/chaosmaster/amonet-sloane>
- Original LineageOS 12.1 Sloane release thread:
  <https://xdaforums.com/t/rom-unofficial-5-lineageos-12-1-for-fire-tv-2-sloane.4016981/>
- Verified Sloane LineageOS build listing:
  <https://androidfilehost.com/?fid=4349826312261770104>
- TWRP command-line reference:
  <https://twrp.me/faq/openrecoveryscript.html>
