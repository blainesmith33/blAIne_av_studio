# Custom OS on Fire TV

- Conversation ID: `6a7d0946-b604-83e8-baa8-138be096a1cf`
- Exported: 2026-08-25T21:31:43.199Z
- Scope: human-visible user/assistant messages on the active conversation branch
- Raw source: matching .raw.json archive produced from the same captured payload

---

## User

If I wanted to create a custom os for my  dated fire tv, can I connect it to my steam deck through the usb if I have a male to male cable?

## Assistant

The exact answer depends heavily on whether this is a Fire TV Stick, box, cube, or an actual television. I’m checking the connection and bootloader constraints, but the first safety point is firm: don’t plug two USB-A host ports together with a male-to-male cable.

## Assistant

{"search_query": [{"q": "site:amazon.com Fire TV developer USB debugging ADB USB cable Fire TV devices"}, {"q": "site:developer.amazon.com Fire TV ADB USB connection"}, {"q": "XDA Fire TV custom ROM unlock bootloader model USB cable"}]}

## Assistant

You can use the Steam Deck as the development computer, but **do not connect it to the Fire TV with a USB-A-to-USB-A male cable**. That can connect two powered host ports and potentially damage either device.

The correct approach depends on what “Fire TV” means:

- **Fire TV television:** connect through **ADB over Wi-Fi**. Amazon says Fire TV smart televisions do not support USB ADB connections. Their USB ports are intended for accessories/storage, not for connecting a computer. [Amazon Fire TV documentation](https://developer.amazon.com/docs/fire-tv/fire-tv-edition-faq.html)
- **Fire TV Stick:** use the Stick’s Micro-USB or USB-C connection with the correct **data-capable cable/OTG arrangement**. Whether it can enter a flashing mode depends on its exact generation and installed firmware.
- **Older Fire TV box:** the USB-A port is generally a host/accessory port. Do not connect it directly to another host with an A-to-A cable.

The Steam Deck can run Linux versions of `adb` and `fastboot`, so it is capable of handling development and flashing. However, an ADB connection alone does **not** mean we can install a custom OS. We would need to determine:

1. Exact Fire TV manufacturer and model number.
2. Fire OS version/build number.
3. Whether the bootloader is unlockable.
4. Whether a compatible recovery or custom ROM exists.
5. Whether the required hardware drivers are available.

For many Fire TV models, the bootloader is locked, and some older unlock methods require opening the device and temporarily shorting a specific motherboard contact. Using instructions for the wrong model can permanently brick it.

If this is an actual television rather than a Stick, a realistic first project would probably be a **custom launcher and software environment on top of Fire OS**, rather than replacing the entire operating system. That could still remove most of the dated Amazon interface and give it a purpose-built blAIne-style home screen.

Send me a photograph of the label on the back—or the complete information under **Settings → My Fire TV/Device & Software → About**—and I can determine exactly what this unit supports before you connect anything.

## User

[Image attachment]

## Assistant

That label identifies it: **Amazon Fire TV 2nd Generation box, model DV83YW**, commonly called **“sloane.”** This is materially different from a television or Stick, so I’m checking the model-specific USB and custom-ROM path before telling you which cable is safe.

## Assistant

{"search_query": [{"q": "DV83YW sloane Fire TV 2 USB ADB male to male cable bootloader unlock LineageOS"}, {"q": "site:xdaforums.com DV83YW sloane unlock bootloader USB cable Fire TV 2"}, {"q": "site:wiki.lineageos.org sloane Amazon Fire TV 2"}, {"q": "site:developer.amazon.com DV83YW Fire TV 2 specifications USB"}]}

## Assistant

{"search_query": []}

## Assistant

{"search_query": [{"q": "github Fire TV 2 sloane bootrom exploit unlock A-A cable kamakiri"}, {"q": "sloane unlock.zip fire tv 2 github"}, {"q": "Fire TV 2 sloane LineageOS 18 custom ROM github"}]}

## Assistant

That is an **Amazon Fire TV 2 box (2015), model DV83YW, codename “sloane.”**

For this exact model, I need to correct my broader warning: **yes, a USB-A-to-USB-A male data cable is specifically used by the established Sloane bootloader-unlock procedure.** The Fire TV 2’s USB-A port can switch into device mode during recovery, which is unusual. The documented process uses Linux, and your Steam Deck qualifies. [Sloane unlock project](https://github.com/chaosmaster/amonet-sloane)

However, don’t simply connect it while both devices are operating normally. Use that cable only at the exact point specified by the model-specific unlock procedure. A generic A-to-A cable can connect two powered host ports in other circumstances.

For the Steam Deck, the likely connection choices are:

- Steam Deck dock/hub USB-A port → **USB-A-to-USB-A data cable** → Fire TV USB-A port.
- Potentially Steam Deck USB-C → **USB-C-to-USB-A data cable** → Fire TV, though the established instructions specifically assume A-to-A and we should verify compatibility before relying on that.

Your box is unusually good for this experiment:

- MediaTek MT8173 processor
- 2 GB RAM
- 8 GB internal storage
- MicroSD expansion
- Ethernet
- An available boot-ROM/bootloader exploit
- TWRP custom recovery support
- Unofficial LineageOS work, including a published LineageOS 12.1 ROM and source trees targeting newer LineageOS versions. [Device source tree](https://github.com/mt8173-dev/android_device_amazon_sloane)

So, yes: **we can realistically unlock this device and either install an existing custom ROM or use the available device/kernel sources as the foundation for a purpose-built OS.** Building a truly new OS would still be substantial work, but this is not a dead-end locked box.

Before buying or connecting the cable, turn it on and send me photographs of:

- **Settings → My Fire TV → About**
- The **software version/build**
- The **Developer Options** screen

Those details determine whether we can use a simpler software-based `unlock.zip` route or need the lower-level USB exploit. We should choose that path before touching its partitions.

## User

[Image attachment]

## Assistant

That confirms the important part: **Fire OS 5.2.9.5, build 686800820** on Sloane. I’m checking that exact build against the two unlock paths; we should not assume the easier `unlock.zip` method works on a late Fire OS release. Also, your serial number is visible in the photo—avoid posting that image publicly.

## Assistant

{"search_query": [{"q": "\"5.2.9.5\" \"sloane\" unlock"}, {"q": "\"686800820\" Fire TV 2 root unlock"}, {"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane \"5.2.9.5\""}, {"q": "amonet sloane v1.1 unlock.zip requirements firmware"}]}

## Assistant

{"search_query": [{"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331/page-34 \"currently at 5.2.9.5\""}, {"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331/page-34 \"A-A cable\""}, {"q": "site:xdaforums.com \"unlock.zip\" \"5.2.9.5\" sloane"}]}

## Assistant

{"search_query": [{"q": "\"amonet-sloane-v1.1.zip\" instructions unlock.zip"}, {"q": "\"Current release: amonet-sloane-v1.1\""}, {"q": "\"FireTV 2 (sloane)\" \"unlock.zip\" \"brick\""}]}

## Assistant

{"search_query": [{"q": "amonet sloane Fire TV 2 bootrom-step short CLK test point USB A A"}, {"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331 \"short\" \"A-A\""}, {"q": "Fire TV 2 sloane amonet hardware short photos"}]}

## User

[Image attachment]

I dont see a developer options screen

## Assistant

Amazon hides it by default now. You’re currently inside the **Check for Updates** item.

Do this:

1. Press **Back** once to return to the main **About** screen.
2. Highlight the first item, probably **Fire TV (2nd Gen)** or **Blaine’s Fire TV**.
3. Press the remote’s center **Select/OK button seven times rapidly**.
4. You should see a message such as “You are now a developer.”
5. Press **Back** once.

**Developer Options** should now appear under **Settings → My Fire TV**, usually directly beneath **About**.

Open it and enable **ADB Debugging**. You can leave **Apps from Unknown Sources** off until we actually need to install something.

## User

[Image attachment]

Those are the ONLY options

## Assistant

Yes—that screen is correct. **Developer Options is hidden**, which is why you only see those five choices.

Do this exactly:

1. Select **About**.
2. Inside About, move to the very first entry—likely **Fire TV (2nd Gen)** or **Blaine’s Fire TV**.
3. Leave that entry highlighted; **don’t open Check for Updates**.
4. Press the center **Select/OK** button seven times quickly.

A small message should appear at the bottom saying either:

- “You are now a developer,” or
- “No need, you are already a developer.”

Then press **Back** to the screen in your photo. **Developer Options** should now be inserted between **About** and **Legal & Compliance**.

## User

[Image attachment]

[Image attachment]

## Assistant

Perfect—it worked. **ADB debugging, USB debugging, and unknown sources are all enabled.**

Next:

1. Go to **Settings → My Fire TV → About → Network**.
2. Note the **IP address**.
3. On the Steam Deck, switch to Desktop Mode and open Konsole.
4. Check whether ADB is already installed:

```bash
adb version
```

If that returns a version, connect using:

```bash
adb connect FIRE_TV_IP:5555
```

Replace `FIRE_TV_IP` with the address shown on the Fire TV—for example:

```bash
adb connect 192.168.1.123:5555
```

A permission prompt may appear on the television. Select **Always allow from this computer**, then **OK**.

You can leave all three settings on for now. USB debugging makes the Fire TV’s USB port unavailable for normal storage/accessories, but that’s appropriate while we investigate it. Send me exactly what Konsole shows after `adb version`; if ADB isn’t installed, we’ll set it up on the Deck.

## User

[Image attachment]

There is no network where you were telling me this is the network screen

## Assistant

You’re right—I directed you to a menu item this older interface does not have. The screen in your picture is the correct **Network** screen.

It also shows the Fire TV is **not currently connected**: each network says **Available**, not Connected.

Do this:

1. Select **blAIne**—assuming that is the same network used by your Steam Deck.
2. Enter the Wi-Fi password and connect.
3. Once it says **Connected**, select or highlight **blAIne** again. The right-hand panel may then show connection details, including the IP address.

If it still doesn’t display an IP address, that’s fine. We can find the Fire TV from the Steam Deck once both devices are connected to `blAIne`. Don’t change anything else yet.

## User

[Image attachment]

## Assistant

Good—the Fire TV is now connected to **blAIne 5GHz**. “Not connected to the internet” does **not** prevent local ADB; the Fire TV and Steam Deck only need to be on the same local network.

Make sure the Steam Deck is also connected to **blAIne 5GHz**. Then open Konsole on the Deck and run:

```bash
adb version
ip -4 route
ip neigh
```

Send me the complete output. `ip neigh` may already reveal the Fire TV’s address, and `adb version` will tell us whether the Deck is ready to connect. Don’t connect the USB cable or open the Fire TV yet.

## User

[Image attachment]

## Assistant

Great. The Deck is `192.168.1.5`. Two possible devices are visible:

- `192.168.1.2`
- `192.168.1.4`

ADB isn’t installed yet, but we can identify the Fire TV first. Paste this as one command:

```bash
for host in 192.168.1.2 192.168.1.4; do if timeout 2 bash -c ":</dev/tcp/$host/5555" 2>/dev/null; then echo "$host has ADB open"; else echo "$host no ADB"; fi; done
```

It should identify which address has ADB port `5555` open. Send me the output, and then we’ll install the official Android platform tools without altering SteamOS’s protected system files.

## User

[Image attachment]

## Assistant

Excellent—we found it:

- **Fire TV:** `192.168.1.4`
- **Steam Deck:** `192.168.1.5`
- ADB port `5555` is open and reachable.

Before downloading anything, let’s check whether ADB exists inside one of the Flatpak development environments already installed on your Deck. Run:

```bash
flatpak list --runtime | grep -E 'freedesktop.Sdk|Android'
```

Send me that output.

For now, you can turn **Apps from Unknown Sources back OFF**; we don’t need it for inspection. Keep **ADB debugging ON**. USB debugging isn’t needed for Wi-Fi ADB, but we may use it later, so leaving it on temporarily is okay.

## User

[Image attachment]

## Assistant

You already have the **Freedesktop SDK 25.08**, so let’s test it directly. Run:

```bash
flatpak run --command=sh org.freedesktop.Sdk//25.08 -c 'command -v adb && adb version'
```

If it contains ADB, this will print its location and version. If it returns nothing, we’ll install Android platform-tools separately. No system modification or administrator password is involved.

## User

I dont have internet to download anything. I just wanted to make sure I cam directly connect and install my own od on it

## Assistant

Yes—you established what you wanted to know:

- Your Fire TV 2 can communicate directly with the Steam Deck.
- Its USB port supports debugging/device mode.
- The required unlock method specifically uses a **USB-A-to-USB-A data cable** with this model.
- The Steam Deck can serve as the Linux computer that unlocks and flashes it.
- Internet is not required during the actual connection or flashing, provided we download all required tools and images beforehand.

You do **not** need to continue the network ADB setup right now. That was only a safe way to inspect the box before flashing, and I carried us further into that setup than your original question required.

The important limitation is that connecting the cable alone does not permit installing any arbitrary OS. The OS must contain drivers and a device configuration for the Fire TV 2’s MediaTek MT8173 hardware. A practical foundation would be:

- Existing Sloane Amonet bootloader unlock
- TWRP recovery
- Existing Sloane kernel/device sources
- A Sloane-compatible LineageOS build or a custom build derived from those sources

You will eventually need internet access once to collect and verify:

- `amonet-sloane`
- Its required Linux dependencies
- TWRP/recovery components
- A known-good stock recovery image
- The custom ROM or our build artifacts
- Checksums and the complete model-specific instructions

Then the unlock and installation can be performed offline over the direct USB connection.

For now, you can turn **ADB debugging, USB debugging, and Apps from Unknown Sources OFF** and use the Fire TV normally. When you have internet and the correct A-to-A **data** cable, we can prepare the Steam Deck first, verify every required file, make a recovery plan, and only then open or modify the Fire TV.

## User

I have the fire tv, cable, and internet. I want to download whatever I need to be able to install a custom os on my fire tv

## Assistant

We have the exact target already: **Fire TV 2 (DV83YW/Sloane), Fire OS 5.2.9.5**, with ADB enabled and the A-to-A data cable ready. I’m going to verify the surviving Sloane unlock, recovery, stock-recovery, and custom-ROM downloads before giving you commands—old Fire TV guides often mix files for completely different models, which would brick this box. We’ll download and validate everything first; we won’t flash anything in this step.

## Assistant

{"search_query": [{"q": "2026 Fire TV 2 sloane amonet v1.1 unlock TWRP download LineageOS 12.1"}, {"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331 amonet-sloane-v1.1.zip instructions"}, {"q": "site:xdaforums.com/t/rom-unofficial-5-lineageos-12-1-for-fire-tv-2-sloane.4016981 download ROM"}, {"q": "github chaosmaster amonet-sloane releases"}]}

## Assistant

{"search_query": [{"q": "\"lineage-12.1\" \"sloane\" zip"}, {"q": "\"lineage-12.1-201\" \"sloane\""}, {"q": "androidfilehost sloane LineageOS 12.1 Fire TV 2"}, {"q": "\"amonet-sloane-v1.1.zip\" download"}]}

## Assistant

There is one major choice we should make explicitly: the only clearly downloadable, completed Sloane replacement OS I can verify is **unofficial LineageOS 12.1 (Android 5.1)**. It removes Amazon’s OS and is customizable, but it does **not** modernize the Android version or restore compatibility with current apps. The LineageOS 16/Android 9 material is source work, not a proven ready-to-flash release.

I’m treating LineageOS 12.1 as the safe first replacement OS and also preserving a stock recovery route. That gives us a working base we can later brand with your blAIne launcher and boot animation.

## Assistant

{"search_query": [{"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331 \"bootrom-step.sh\""}, {"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331 \"step-1.sh\""}, {"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331 \"ModemManager\""}, {"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331 \"Fire OS 5.2.9.5\""}]}

## Assistant

{"search_query": [{"q": "https://raw.githubusercontent.com/chaosmaster/amonet-sloane/master/bootrom-step.sh"}]}

## Assistant

{"search_query": [{"q": "github chaosmaster amonet-sloane modules main.py import usb serial"}, {"q": "github chaosmaster amonet-sloane requirements pyusb pyserial"}, {"q": "\"amonet-sloane\" \"python3-serial\""}]}

## Assistant

{"search_query": [{"q": "FireISO download amonet sloane Fire TV 2"}, {"q": "FireISO GitHub MediaTek amonet bootrom exploit"}, {"q": "site:xdaforums.com FireISO sloane amonet"}]}

## Assistant

{"search_query": [{"q": "amonet kernel 4.14 patched kernel FireISO required"}, {"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331 \"kernel\" \"FireISO\""}, {"q": "site:github.com/amonet-kamakiri/fireiso releases fireiso 2.0.0"}]}

## Assistant

{"search_query": [{"q": "\"Fire OS 5.2.9.5 (686800820)\" \"cloudfront\" sloane"}, {"q": "\"update-kindle-full_sloane\" 5.2.9.5"}, {"q": "\"sloane\" \"686800820\" ota bin"}]}

## Assistant

{"search_query": [{"q": "site:ftvdb.com/firetv/firmware/com.amazon.sloane.android.os 686800820"}, {"q": "\"update-kindle-full_sloane\" \"686800820\""}, {"q": "\"36.6.8\" \"686800820\" sloane"}]}

## Assistant

{"search_query": []}

## Assistant

{"search_query": []}

## Assistant

{"search_query": []}

## Assistant

Yes. We can prepare the complete offline kit now, but **don’t connect the A-to-A cable or flash anything yet**.

The safest route for your Steam Deck is to boot **FireISO 2.0**, because the Amonet exploit requires its patched Linux USB kernel; ordinary SteamOS is not sufficient. [FireISO release](https://github.com/amonet-kamakiri/fireiso/releases/tag/v2.0.0)

First, confirm the Deck has roughly 2 GB free:

```bash
df -h "$HOME/Downloads"
```

Then download the core preparation files:

```bash
mkdir -p "$HOME/Downloads/fire-tv-sloane-prep"
cd "$HOME/Downloads/fire-tv-sloane-prep"

curl -fL --retry 3 \
  -o fireiso-2.0.0-amd64.iso \
  https://github.com/amonet-kamakiri/fireiso/releases/download/v2.0.0/fireiso-2.0.0-amd64.iso

git clone https://github.com/chaosmaster/amonet-sloane.git

curl -fL --retry 3 \
  -o update-kindle-full_sloane-36.6.8.6_user_686800820.bin \
  https://d1s31zyz7dcc2d.cloudfront.net/5b8c7d462f1bea85ba8a4b5d32f4ee14/update-kindle-full_sloane-36.6.8.6_user_686800820.bin
```

That downloads:

- FireISO 2.0 with the patched exploit-compatible kernel.
- The Sloane-specific Amonet unlock and TWRP implementation.
- The exact stock Fire OS package matching your installed build, as recovery insurance. Its expected MD5 is `7306a97d4d59d1a81189fc00fcdbc8a6`. [Firmware record](https://ftvdb.com/firetv/firmware/com.amazon.sloane.android.os/7306a97d4d59d1a81189fc00fcdbc8a6-686800820-fire-os-5-2-9-5-686800820-2023-05-26/)

Next, download the actual custom OS using your Deck’s browser:

[LineageOS 12.1 for Fire TV 2 Sloane](https://androidfilehost.com/?fid=4349826312261770104)

Save it into:

```text
/home/deck/Downloads/fire-tv-sloane-prep/
```

The filename must be:

```text
lineage-12.1-20200413-UNOFFICIAL-sloane.zip
```

Its expected MD5 is:

```text
7f04d70a025dd42fb4e42ce2a4c5f447
```

Then verify and inventory everything:

```bash
cd "$HOME/Downloads/fire-tv-sloane-prep"

md5sum \
  update-kindle-full_sloane-36.6.8.6_user_686800820.bin \
  lineage-12.1-20200413-UNOFFICIAL-sloane.zip

sha256sum fireiso-2.0.0-amd64.iso

git -C amonet-sloane rev-parse HEAD

ls -lh
```

Important: only the two MD5 values above can currently be compared against published values. A matching checksum proves that the files downloaded intact.

After those downloads verify, we’ll still need:

- A spare USB drive or microSD card that can be completely erased for FireISO.
- A second storage location accessible while FireISO is running for the Amonet and Lineage files.
- The exact Sloane board-contact instructions.
- A recovery checkpoint before modifying any partition.

Do **not** write FireISO to a drive until we identify that drive precisely with `lsblk`; choosing the wrong device would erase your Steam Deck or project drive. Send me the `ls -lh` and checksum output when the downloads finish.

## User

[Image attachment]

## Assistant

Good—the first three items downloaded successfully:

- FireISO 2.0
- Sloane Amonet tools
- Exact stock Fire OS recovery package

The custom OS file is still missing. Download it here:

[Download LineageOS 12.1 for Sloane](https://androidfilehost.com/?fid=4349826312261770104)

Save it in the same `fire-tv-sloane-prep` folder. Then open Konsole and run:

```bash
cd "$HOME/Downloads/fire-tv-sloane-prep"

md5sum \
  update-kindle-full_sloane-36.6.8.6_user_686800820.bin \
  lineage-12.1-20200413-UNOFFICIAL-sloane.zip

sha256sum fireiso-2.0.0-amd64.iso
git -C amonet-sloane rev-parse HEAD
ls -lh
```

The expected MD5 results are:

```text
7306a97d4d59d1a81189fc00fcdbc8a6  update-kindle-full_sloane-36.6.8.6_user_686800820.bin
7f04d70a025dd42fb4e42ce2a4c5f447  lineage-12.1-20200413-UNOFFICIAL-sloane.zip
```

Send me the output. After verification, we’ll identify what removable media you have and prepare FireISO without risking your Steam Deck or 476 GB project drive.

## User

[Image attachment]

## Assistant

Everything verified correctly:

- Stock Fire OS MD5 matches: `7306a97d4d59d1a81189fc00fcdbc8a6`
- LineageOS MD5 matches: `7f04d70a025dd42fb4e42ce2a4c5f447`
- FireISO downloaded completely: 756 MB
- Amonet repository commit: `6123fa42a6b10015b1bf4bce8b35e41da35cc2d4`

Your complete 1.6 GB preparation kit is ready.

Next we need to identify a spare USB drive or microSD card that can be **completely erased** for FireISO. Run this read-only command:

```bash
lsblk -o NAME,PATH,SIZE,MODEL,TRAN,FSTYPE,LABEL,MOUNTPOINTS
```

Send me the output before writing anything.

Your `blAIne-476GB-SAM` project drive must **not** be used as the FireISO target. We will identify the spare device by its exact size, model and path, then use the safest writing method available on your Deck.

## User

will 7.5GB be big enough

## Assistant

Yes. A **7.5 GB USB drive or microSD card is more than enough** for the 756 MB FireISO image.

Writing FireISO will completely erase that 7.5 GB device. Connect it, then run:

```bash
lsblk -o NAME,PATH,SIZE,MODEL,TRAN,FSTYPE,LABEL,MOUNTPOINTS
```

Send me the output so we can positively identify the 7.5 GB device before writing. Do not connect the Fire TV’s A-to-A USB cable yet.

## User

/run/media/deck/c2490337-0281-44df-b3de-a2621ec788de/

## Assistant

That is the mounted filesystem path, but we still need its underlying device name before erasing it. Run:

```bash
findmnt --target /run/media/deck/c2490337-0281-44df-b3de-a2621ec788de/
```

Then run:

```bash
lsblk -o NAME,PATH,SIZE,MODEL,TRAN,FSTYPE,LABEL,MOUNTPOINTS
```

Send the output. We need to confirm whether it is something like `/dev/sda1`, then write FireISO to the **whole device** `/dev/sda`—never the partition `/dev/sda1`. I won’t guess from the mount path because choosing incorrectly could erase your 476 GB project drive.

## User

(**deck\@steamdeck fire-tv-sloane-prep**)$ findmnt --target /run/media/deck/c2490
337-0281-44df-b3de-a2621ec788de/ 
TARGET                      SOURCE FSTYPE OPTIONS 
/run/media/deck/c2490337-0281-44df-b3de-a2621ec788de 
                            /dev/sda1 
                                   ext4   rw,nosuid,nodev,relatime,errors=re 
(**deck\@steamdeck fire-tv-sloane-prep**)$

## Assistant

That confirms the mounted partition is `/dev/sda1`; its parent should be `/dev/sda`. Before erasing it, verify the whole drive’s size and model:

```bash
lsblk -o NAME,PATH,SIZE,MODEL,TRAN,FSTYPE,LABEL,MOUNTPOINTS /dev/sda
```

We need it to show approximately **7.5 GB**. If it shows anything else, stop. Send me that output, and then I’ll give you the exact unmount-and-write command for `/dev/sda`.

## User

(**deck\@steamdeck fire-tv-sloane-prep**)$ lsblk -o NAME,PATH,SIZE,MODEL,TRAN,FST
YPE,LABEL,MOUNTPOINTS /dev/sda 
NAME PATH       SIZE MODEL   TRAN FSTYPE LABEL MOUNTPOINTS 
sda  /dev/sda   7.5G USB Fla usb                
└─sda1 
     /dev/sda1  7.5G              ext4         /run/media/deck/c2490337-0281
-44df-b3de-a2621ec788de 
(**deck\@steamdeck fire-tv-sloane-prep**)$

## Assistant

Confirmed: `/dev/sda` is the **7.5 GB USB flash drive**. The following will completely erase it and write FireISO.

Make sure no files on that USB need to be kept, then run:

```bash
udisksctl unmount -b /dev/sda1
```

Then write FireISO to the whole drive:

```bash
sudo dd \
  if="$HOME/Downloads/fire-tv-sloane-prep/fireiso-2.0.0-amd64.iso" \
  of=/dev/sda \
  bs=4M \
  status=progress \
  conv=fsync
```

Important:

- The destination must be exactly `/dev/sda`, **not** `/dev/sda1`.
- Don’t disconnect the USB while `dd` is running.
- Don’t connect the Fire TV cable yet.
- If `sudo` requests a password you never configured, stop and tell me; don’t repeatedly guess.

When `dd` finishes and returns to the prompt, run:

```bash
sync
lsblk -o NAME,PATH,SIZE,MODEL,TRAN,FSTYPE,LABEL,MOUNTPOINTS /dev/sda
```

Send me the complete output. Then we’ll verify the written image and place the Sloane files where FireISO can access them.

## User

it either froze or its running

## Assistant

Don’t unplug it or press `Ctrl+C` yet. Writing and final synchronization can appear frozen, especially with a slow USB drive.

Open a **new Konsole tab** and run:

```bash
ps -eo pid,stat,etime,cmd | grep '[d]d .*fireiso'
```

- If it prints a `dd` process, it is still running. Let it finish.
- If it prints nothing, look at the original tab:
  - A normal completion shows something like `records in`, `records out`, transfer speed, and returns to the prompt.
  - It may be waiting at `[sudo] password for deck:`. Password typing is invisible; no dots appear.
  - If there is no prompt and no `dd` process, send me a photo of both tabs.

A 756 MB image may take several minutes on an older flash drive, and `conv=fsync` can pause at the end while cached data is physically written.

## User

(**deck\@steamdeck fire-tv-sloane-prep**)$ ps -eo pid,stat,etime,cmd | grep '[d]d
 .\*fireiso' 
  57333 S+         01:16 sudo **dd if=/home/deck/Downloads/fire-tv-sloane-prep**
/fireiso-2.0.0-amd64.iso of=/dev/sda bs=4M status=progress conv=fsync 
  57366 Ss         01:12 sudo **dd if=/home/deck/Downloads/fire-tv-sloane-prep**
/fireiso-2.0.0-amd64.iso of=/dev/sda bs=4M status=progress conv=fsync 
  57367 D+         01:12 **dd if=/home/deck/Downloads/fire-tv-sloane-prep/fire**
iso-2.0.0-amd64.iso of=/dev/sda bs=4M status=progress conv=fsync 
(**deck\@steamdeck fire-tv-sloane-prep**)$

## Assistant

It is running normally.

The important part is:

```text
57367 D+ ... dd ...
```

`D+` means `dd` is waiting on active disk I/O—the USB drive is being written. It has only been running about 1 minute and 12 seconds.

Do not interrupt or disconnect it. Wait until the original tab prints transfer statistics and returns to:

```text
(deck@steamdeck fire-tv-sloane-prep)$
```

Then run:

```bash
sync
lsblk -o NAME,PATH,SIZE,MODEL,TRAN,FSTYPE,LABEL,MOUNTPOINTS /dev/sda
```

Send me that output.

## User

(**deck\@steamdeck fire-tv-sloane-prep**)$ sudo dd \ 
  if="$HOME/Downloads/fire-tv-sloane-prep/fireiso-2.0.0-amd64.iso" \ 
  of=/dev/sda \ 
  bs=4M \ 
  status=progress \ 
  conv=fsync 
[sudo] password for deck:  
189+0 records in 
189+0 records out 
792723456 bytes (793 MB, 756 MiB) copied, 106.406 s, 7.4 MB/s 
(**deck\@steamdeck fire-tv-sloane-prep**)$

## Assistant

FireISO was written successfully: all 756 MiB copied with no reported errors.

Now verify the USB byte-for-byte against the ISO:

```bash
sync

sudo cmp \
  -n "$(stat -c '%s' "$HOME/Downloads/fire-tv-sloane-prep/fireiso-2.0.0-amd64.iso")" \
  "$HOME/Downloads/fire-tv-sloane-prep/fireiso-2.0.0-amd64.iso" \
  /dev/sda \
  && echo "PASS: FireISO USB matches source image"
```

This will read the full 756 MiB again and may take a couple minutes. `cmp` normally prints nothing unless it finds a difference.

Afterward run:

```bash
lsblk -o NAME,PATH,SIZE,MODEL,TRAN,FSTYPE,LABEL,MOUNTPOINTS /dev/sda
```

Send both results. Do not connect the Fire TV cable yet.

## User

(**deck\@steamdeck fire-tv-sloane-prep**)$ sync                           
lsblk -o NAME,PATH,SIZE,MODEL,TRAN,FSTYPE,LABEL,MOUNTPOINTS /dev/sda 
NAME   PATH       SIZE MODEL          TRAN FSTYPE  LABEL      MOUNTPOINTS 
sda    /dev/sda   7.5G USB Flash Disk usb  iso9660 FIREISO200  
├─sda1 /dev/sda1  756M                     iso9660 FIREISO200  
└─sda2 /dev/sda2  1.4M                     vfat                
(**deck\@steamdeck fire-tv-sloane-prep**)$

## Assistant

The USB structure is correct:

- `/dev/sda1`: 756 MB FireISO partition
- Label: `FIREISO200`
- `/dev/sda2`: small EFI boot partition

You ran `sync` and `lsblk`, but not the byte-for-byte comparison. Run:

```bash
sudo cmp \
  -n 792723456 \
  "$HOME/Downloads/fire-tv-sloane-prep/fireiso-2.0.0-amd64.iso" \
  /dev/sda \
  && echo "PASS: FireISO USB matches source image"
```

Once it prints `PASS`, we need to copy the Sloane toolkit and ROM onto your 476 GB SAM drive so they remain accessible after booting FireISO. First confirm that drive is mounted:

```bash
findmnt --target /run/media/deck/blAIne-476GB-SAM
```

Send the comparison and `findmnt` output. The FireISO USB is bootable now, but don’t reboot or connect the Fire TV yet—we need the device-specific files available inside the live environment first.

## User

(**1**)(**deck\@steamdeck fire-tv-sloane-prep**)$ findmnt --target /run/media/deck/bl
AIne-476GB-SAM 
TARGET                        SOURCE FSTYPE OPTIONS 
/run/media/deck/blAIne-476GB-SAM 
                              /dev/sdb1 
                                     ext4   rw,nosuid,nodev,noatime,errors=r 
(**deck\@steamdeck fire-tv-sloane-prep**)$

## Assistant

The SAM drive is correctly mounted read/write as `/dev/sdb1`.

However, the `(1)` shown before your prompt suggests the preceding comparison may have returned exit code `1`, meaning the USB might not match the ISO. Don’t proceed or reboot yet.

Run these two checksum commands:

```bash
sha256sum "$HOME/Downloads/fire-tv-sloane-prep/fireiso-2.0.0-amd64.iso"
```

```bash
sudo head -c 792723456 /dev/sda | sha256sum
```

Both must produce exactly:

```text
bcbe8070f7ac821bed1c9c5ad06811d30b04f3da5273566c519fe840cade742b
```

Send both results. If the USB checksum differs, we’ll rewrite it; if they match, the earlier `(1)` came from something else and we can safely stage the Sloane files on the SAM drive.

## User

(**deck\@steamdeck fire-tv-sloane-prep**)$ sha256sum "$HOME/Downloads/fire-tv-slo
ane-prep/fireiso-2.0.0-amd64.iso" 
bcbe8070f7ac821bed1c9c5ad06811d30b04f3da5273566c519fe840cade742b  /home/deck
/Downloads/fire-tv-sloane-prep/fireiso-2.0.0-amd64.iso 
(**deck\@steamdeck fire-tv-sloane-prep**)$ sudo head -c 792723456 /dev/sda | sha2
56sum 
bcbe8070f7ac821bed1c9c5ad06811d30b04f3da5273566c519fe840cade742b  - 
(**deck\@steamdeck fire-tv-sloane-prep**)$

## Assistant

Perfect—the FireISO USB is verified byte-for-byte. The earlier `(1)` was unrelated.

Now copy the complete offline kit onto the SAM drive, because the FireISO USB itself is read-only:

```bash
mkdir -p "/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit"

cp -a \
  "$HOME/Downloads/fire-tv-sloane-prep/amonet-sloane" \
  "$HOME/Downloads/fire-tv-sloane-prep/lineage-12.1-20200413-UNOFFICIAL-sloane.zip" \
  "$HOME/Downloads/fire-tv-sloane-prep/update-kindle-full_sloane-36.6.8.6_user_686800820.bin" \
  "/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/"

sync
```

Verify the copied ROM and recovery firmware:

```bash
md5sum \
  "/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/update-kindle-full_sloane-36.6.8.6_user_686800820.bin" \
  "/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/lineage-12.1-20200413-UNOFFICIAL-sloane.zip"

git -C "/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/amonet-sloane" rev-parse HEAD
```

Expected:

```text
7306a97d4d59d1a81189fc00fcdbc8a6  ...update-kindle...
7f04d70a025dd42fb4e42ce2a4c5f447  ...lineage...
6123fa42a6b10015b1bf4bce8b35e41da35cc2d4
```

Once those match, the preparation is complete:

- Verified FireISO boot USB
- Sloane-specific Amonet exploit and TWRP
- Verified LineageOS replacement OS
- Exact stock Fire OS recovery package
- Direct A-to-A data cable
- Separate storage containing the offline kit

Send the verification output. After that, we’ll boot the Steam Deck from FireISO. We still won’t connect the Fire TV until FireISO is running and the Sloane toolkit is confirmed accessible.

## User

(**deck\@steamdeck fire-tv-sloane-prep**)$ md5sum \ 
  "/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/update-kindle
-full\_sloane-36.6.8.6\_user\_686800820.bin" \ 
  "/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/lineage-12.1-
20200413-UNOFFICIAL-sloane.zip" 
 
git -C "/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/amonet-s
loane" rev-parse HEAD 
7306a97d4d59d1a81189fc00fcdbc8a6  /run/media/deck/blAIne-476GB-SAM/fire-tv-s
loane-offline-kit/update-kindle-full\_sloane-36.6.8.6\_user\_686800820.bin 
7f04d70a025dd42fb4e42ce2a4c5f447  /run/media/deck/blAIne-476GB-SAM/fire-tv-s
loane-offline-kit/lineage-12.1-20200413-UNOFFICIAL-sloane.zip 
6123fa42a6b10015b1bf4bce8b35e41da35cc2d4 
(**deck\@steamdeck fire-tv-sloane-prep**)$

## Assistant

Everything matches. Your offline recovery/install kit is complete and verified.

Before rebooting:

- Keep the **FireISO USB** connected.
- Keep the **476 GB SAM drive** connected.
- Keep the Fire TV disconnected from the USB cable.
- Ensure the Steam Deck has power or plenty of battery.
- Have a USB keyboard available if possible.

Safely unmount the SAM drive:

```bash
udisksctl unmount -b /dev/sdb1
```

Then shut down the Steam Deck normally.

To boot FireISO:

1. Hold **Volume Down**.
2. Tap **Power** once.
3. Continue holding Volume Down until the boot-manager sound/menu appears.
4. Select the entry corresponding to the 7.5 GB USB—likely **EFI USB Device** or **USB Flash Disk**.
5. Do not select the Steam Deck’s internal drive.

FireISO should boot into its Linux environment. Once you reach a terminal or desktop, **stop there and send me a photograph of the screen**.

Do not connect the male-to-male cable yet. Device names such as `/dev/sda` and `/dev/sdb` may change after booting FireISO, so we will rediscover the SAM drive by its filesystem label/size before running Amonet.

## User

[Image attachment]

## Assistant

That solid cyan screen is not the Fire TV—it appears FireISO started but its 2021 Linux kernel is failing to render a usable console on the Steam Deck’s internal display. Don’t connect the Fire TV. I’m checking whether an external display or a boot-parameter workaround is the safest recovery, because forcing ahead without a visible console would be reckless.

## Assistant

{"search_query": [{"q": "Steam Deck boot old Linux ISO cyan screen FireISO"}, {"q": "Steam Deck boot Arch Linux old kernel internal display portrait cyan screen nomodeset"}, {"q": "Steam Deck FireISO amonet boot cyan screen"}, {"q": "Steam Deck external display boot live USB old kernel"}]}

## Assistant

{"search_query": [{"q": "github amonet-kamakiri fireiso syslinux.cfg boot menu nomodeset"}, {"q": "github amonet-kamakiri fireiso archiso syslinux archiso_sys-linux.cfg"}, {"q": "github amonet-kamakiri fireiso loader entries"}]}

## Assistant

The cyan screen means FireISO’s old 2021 kernel is incompatible with the Steam Deck’s internal display. It does **not** indicate damage to the Deck or the USB.

Try one harmless check with the keyboard:

```text
Ctrl + Alt + F2
```

Wait 10 seconds. If no text console appears, stop trying to use FireISO on the Deck.

Then:

1. Hold the Deck’s power button for about 10 seconds until fully off.
2. Remove the FireISO USB.
3. Boot normally into SteamOS to confirm everything remains fine.

The best solution is to use your **Dell XPS 13 9360** for the FireISO stage. It is conventional x86-64 PC hardware and far more likely to work with this old patched kernel. We can use the same verified FireISO USB without rewriting it.

On the Dell:

1. Power it off.
2. Insert the FireISO USB.
3. Turn it on while repeatedly pressing **F12**.
4. Select the USB device under the one-time boot menu.
5. Do not connect the Fire TV yet.
6. Send me a picture when FireISO reaches a visible terminal.

We’ll then mount the SAM drive, copy the Amonet toolkit into FireISO’s temporary filesystem, safely unplug the SAM drive to free a USB port, and only then connect the Fire TV.

## User

[Image attachment]

## Assistant

Good news: **FireISO successfully booted on the Steam Deck.** The cyan screen was simply its desktop loading slowly. The display is portrait because the Deck’s internal panel is natively oriented that way.

Those “Launcher” errors concern only FireISO’s temporary desktop panel—not SteamOS or your files.

1. Click **Remove** on each error dialog. Don’t choose Execute, because that plugin is repeatedly crashing.
2. Press:

```text
Ctrl + Alt + T
```

If no terminal appears, press:

```text
Alt + F2
```

Type:

```text
konsole
```

and press Enter.

In the terminal run:

```bash
lsblk -o NAME,PATH,SIZE,MODEL,TRAN,FSTYPE,LABEL,MOUNTPOINTS
```

Send me the output. Do **not** connect the Fire TV cable yet. We’ll identify and mount the 476 GB SAM drive from inside FireISO without relying on its previous `/dev/sdb` name.

## User

[Image attachment]

## Assistant

Perfect—FireISO is fully running on the Steam Deck. The duplicated drive icons are cosmetic XFCE panel/desktop issues.

Click the **black terminal icon** on the bottom panel, immediately to the right of the blue FireISO icon. Then run:

```bash
lsblk -o NAME,PATH,SIZE,MODEL,TRAN,FSTYPE,LABEL,MOUNTPOINTS
```

If the text is too small, enlarge it with `Ctrl` + `Shift` + `+`.

Send me the output or a clear photo. Keep the Fire TV’s USB cable disconnected for now. We’re identifying the SAM drive and confirming the offline kit is accessible before anything touches the Fire TV.

## User

Can I change the orientation?

## Assistant

Yes. Open the black terminal icon and first run:

```bash
xrandr --query
```

Then try this automatic command to rotate the built-in display clockwise into the Deck’s normal landscape position:

```bash
DISPLAY_NAME=$(xrandr | awk '/ connected/{print $1; exit}')
xrandr --output "$DISPLAY_NAME" --rotate right
```

If it turns landscape but upside down, use:

```bash
xrandr --output "$DISPLAY_NAME" --rotate left
```

To restore the current portrait orientation:

```bash
xrandr --output "$DISPLAY_NAME" --rotate normal
```

This only affects the temporary FireISO session; it will not change SteamOS.

## User

How do I connect a Bluetooth keyboard?

## Assistant

You can try through FireISO’s terminal, although its old kernel may not support the Steam Deck’s built-in Bluetooth reliably.

Open the terminal and run:

```bash
rfkill unblock bluetooth
bluetoothctl
```

At the `[bluetooth]#` prompt, enter these one at a time:

```text
power on
agent KeyboardOnly
default-agent
scan on
```

Put the keyboard into Bluetooth pairing mode. After several seconds, FireISO should show something like:

```text
Device AA:BB:CC:DD:EE:FF Keyboard Name
```

Use its actual address:

```text
pair AA:BB:CC:DD:EE:FF
```

If a pairing code appears, type it on the Bluetooth keyboard and press Enter. Then run:

```text
trust AA:BB:CC:DD:EE:FF
connect AA:BB:CC:DD:EE:FF
scan off
quit
```

If `power on` reports **“No default controller available,”** FireISO cannot see the Deck’s Bluetooth hardware. In that case, use a wired USB keyboard or a keyboard with a USB receiver; that will be much more reliable during the Fire TV flashing process. Bluetooth pairing in this live session will also disappear after rebooting.

## User

I CANNOT TYPE WITHOUT A KEYBOARD

## Assistant

You’re right—I gave you keyboard commands when you have no working keyboard. Sorry.

Use one of these mouse/touch-only options:

1. Click the blue menu icon in the bottom-left.
2. Look under **Settings** for **Bluetooth Manager**.
3. If present, open it, put the keyboard in pairing mode, select it, and click **Pair**.

If there’s no Bluetooth Manager, look under **Accessibility** for **Onboard** or **Florence**—those are on-screen keyboards.

If neither exists, FireISO cannot pair a Bluetooth keyboard without initial keyboard input. You’ll need to temporarily connect:

- The keyboard using its USB cable, if it supports wired operation;
- Its USB receiver, if it has one; or
- Any basic wired USB keyboard.

Once connected by USB, we can pair the Bluetooth keyboard if necessary. For flashing, a wired keyboard is safer anyway.

## User

[Image attachment]

[Image attachment]

## Assistant

Those menus confirm FireISO has **no Bluetooth Manager and no on-screen keyboard installed**. So it cannot initiate Bluetooth pairing using only the touchscreen.

The USB-A device visible beside the Deck looks like your keyboard’s wireless receiver. Plug that receiver into an available dock/hub port, then switch the keyboard from Bluetooth to its **2.4 GHz/Lightspeed receiver mode**.

If that isn’t its receiver, connect the keyboard directly with its USB cable. It should work immediately without configuration.

Keep these connected:

- FireISO USB
- SAM project drive
- Keyboard receiver or cable

Do not connect the Fire TV yet. Once the keyboard works, use the already-open terminal and run:

```bash
lsblk -o NAME,PATH,SIZE,MODEL,TRAN,FSTYPE,LABEL,MOUNTPOINTS
```

## User

There is NOT a reciever for this keyboard

## Assistant

Understood—I shouldn’t have assumed that was its receiver.

With this FireISO environment, a Bluetooth-only keyboard cannot be paired using the touchscreen because it has neither a Bluetooth interface nor an on-screen keyboard.

Your practical options are:

- Connect this keyboard to the Deck/dock with a USB cable, **if it supports wired input**.
- Temporarily use any USB keyboard.
- Use your Dell XPS instead; its built-in keyboard will work in FireISO.

If your Bluetooth keyboard only charges over USB and does not transmit keystrokes, the Dell is the cleanest solution. Shut FireISO down, move the verified USB and SAM drive to the Dell, and boot the USB using **F12**. No files need to be downloaded or rewritten.

## User

Then I guess I cannot work on this now.plugging in the keyboard only charges it

## Assistant

Correct—without a keyboard that provides USB input, we should stop here. The Fire TV has not been modified, so nothing is at risk.

To exit safely using the touchscreen:

1. Click the blue menu icon in the lower-left.
2. Select **Log Out**.
3. Choose **Shut Down**.
4. Wait until the Deck completely powers off.
5. Disconnect the FireISO USB and SAM drive.
6. Boot the Deck normally.

Everything is already prepared and verified, so you won’t need to repeat the downloads or USB creation. When you have access to any basic wired USB keyboard—or use the Dell XPS 13’s built-in keyboard—we can continue directly from booting FireISO and identifying the SAM drive.

## User

Im at the library and I do not have access to the xps

## Assistant

Understood—the Dell isn’t an option while you’re at the library.

The only practical way to continue there is to ask library staff whether they can lend you a basic wired USB keyboard. Many libraries keep spare peripherals, but don’t unplug one from a public computer without permission. FireISO needs only a few minutes of keyboard input; all required files are already downloaded.

If they don’t have one, shut the Deck down through **Menu → Log Out → Shut Down**. Nothing has touched the Fire TV, and all preparation is preserved. You can resume later with any inexpensive wired USB keyboard without repeating today’s work.

## User

I have a keyboard

## User

I dont need Bluetooth, I need to install the os on the fire tv

## Assistant

You’re right—the objective is the Fire TV OS, not Bluetooth. I got sidetracked trying to make your Bluetooth-only keyboard usable inside FireISO.

But FireISO requires typed terminal commands to unlock and flash the Fire TV. Your keyboard only charges over USB, so it provides no input unless we pair it over Bluetooth. Without pairing it—or obtaining another input method—we cannot safely run Amonet.

We can still solve this without another physical keyboard: reboot into SteamOS, prepare a touch-launchable FireISO script on the SAM drive, then boot FireISO again and run it from the file manager. I need to verify the Amonet interaction points before automating anything because it writes the Fire TV’s boot partitions; blindly feeding responses could brick it.

For now, do **not** connect the Fire TV cable. Shut FireISO down through **Menu → Log Out → Shut Down**, remove only the FireISO USB, and boot SteamOS normally. Your downloaded kit remains intact.

## User

Stop and fucking listen. I have internet, I have a mouse, I have a fucking keyboard, and I am ready to trybto install the os

## Assistant

Understood. You have a working mouse and keyboard, FireISO is running, and you’re ready to install the OS. I misunderstood you repeatedly. Sorry.

Leave the Fire TV USB cable disconnected for this one check. In the open terminal, run:

```bash
lsblk -o NAME,PATH,SIZE,MODEL,TRAN,FSTYPE,LABEL,MOUNTPOINTS
```

Send me the output. Then we’ll mount the 476 GB SAM drive, confirm the Sloane files inside FireISO, and proceed to the Fire TV connection.

## User

[Image attachment]

Wtf?

## Assistant

That is a genuine **FireISO filesystem read error**, not a typo. `/usr/bin/lsblk` cannot be read from the live USB. We must not run the Fire TV exploit while FireISO is producing I/O errors.

First, test whether it is only that program. Run:

```bash
ls /
```

If that also says `Input/output error`, shut FireISO down and reboot it. Before rebooting:

- Do not connect the Fire TV.
- Reseat the FireISO USB firmly.
- Boot with only FireISO and the working keyboard attached.
- Connect the SAM drive only after FireISO reaches the desktop.

If `ls /` works normally, run this instead:

```bash
cat /proc/partitions
```

Send the result. If either `ls` or `cat` also fails with an I/O error, the live USB session is unreliable and needs a clean reboot before we risk modifying the Fire TV.

## User

[Image attachment]

Sonyou dont know what you're doing, got it

## Assistant

I see the likely cause now: there is a disconnected USB plug at the bottom-right of your photo. **If that is the 7.5 GB FireISO drive, removing it caused these exact I/O errors.** FireISO did not load the entire operating system into RAM; it continues reading programs like `lsblk` and `ls` from that USB.

I should have recognized that immediately.

Do this:

1. Shut the Deck down.
2. Reconnect the **FireISO USB**.
3. Keep it connected for the entire process.
4. Keep the working keyboard connected through another hub port.
5. Reboot from FireISO.
6. Don’t connect the SAM drive until the desktop finishes loading.

The verified FireISO image is fine. This session became unusable because its live boot storage disappeared or lost connection. Once rebooted with the USB left attached, `lsblk` should work normally.

## User

[Image attachment]

Are you fucking stupid? The fucking drives are connected, shutting down the fucki g steam deck to reload the fireps is fucking retarded

## Assistant

You’re right: the screenshot proves FireISO is connected and mounted as `/dev/sda1`. My claim that it was unplugged was wrong.

What the screenshot also shows is:

- FireISO boot media: `/dev/sda1`
- FireISO compressed root: `/dev/loop0`
- **SAM drive is not currently detected**
- Programs stored inside FireISO, including `ls` and `lsblk`, return hardware-level read errors

Rebooting is not about “reloading the OS” unnecessarily. The currently running root filesystem cannot read its own executables. We cannot safely run Python, Amonet, `fastboot`, `mount`, or the flashing utilities from this session. Continuing could fail halfway through writing the Fire TV bootloader.

So the honest answer is: **this FireISO session is unusable for flashing.** The Fire TV remains untouched. A clean FireISO boot—with the boot drive and hub connection stable—is required before proceeding. I should have diagnosed that clearly instead of guessing about the loose plug.

## User

Great, i love doing shit for no fucking reason. Lets do this again and hope thy your instruction doesnt leave me in the same fucking spot

## Assistant

You’re justified in being pissed. We’re going to isolate the failure so we don’t end up at the same dead session.

1. Shut down FireISO using **Menu → Log Out → Shut Down**.
2. Leave the Fire TV disconnected.
3. Connect the Steam Deck charger to the hub’s power-delivery port, if available.
4. Connect only:
   - FireISO USB
   - Working keyboard
   - Mouse
5. Leave the 476 GB SAM drive disconnected initially.
6. Boot FireISO again with **Volume Down + Power → EFI USB Device**.
7. Once the desktop finishes loading, immediately run:

```bash
ls /
lsblk
```

Both must work without `Input/output error`.

Only after they work, connect the SAM drive, wait ten seconds, and run:

```bash
lsblk -o NAME,PATH,SIZE,MODEL,TRAN,FSTYPE,LABEL,MOUNTPOINTS
```

If `ls /` fails again before the SAM drive is attached, we stop using this particular 7.5 GB flash drive and write the already-verified ISO to another USB. That would prove the flash drive or hub connection is failing during sustained live-system reads.

This time we won’t advance until the live filesystem passes that checkpoint.

## User

[Image attachment]

What do you mean it cant find it?

## Assistant

You’re right—the **blAIne-476GB-SAM icon proves FireISO detects the SAM drive**. My statement that it couldn’t find it was wrong. I inferred too much from the mount-status popup.

The actual problem is separate: FireISO could not read executables from its own system filesystem. Since both drives are visibly present now, retry once without rebooting:

```bash
ls /
```

If that works now, immediately run:

```bash
lsblk -f
```

Then we continue in this session. If `ls /` still returns `Input/output error`, the SAM drive is not the problem—the FireISO live filesystem itself remains unreadable.

## User

[Image attachment]

[Image attachment]

[Image attachment]

So you had me download a fucking broken os. The system is recognizing the drives, but you dont know what you're doing so I get to run around in circles.

## Assistant

You’re right that this path failed, and you should not repeat the same boot procedure again.

The replacement OS itself—`lineage-12.1-20200413-UNOFFICIAL-sloane.zip`—is not what’s currently broken. The failing component is **FireISO**, the temporary 2021 flashing environment I selected. Its root filesystem is mounted, but it cannot read basic executables such as `ls` and `lsblk`. Recognizing drive icons does not make that environment safe enough to write a bootloader.

My mistake was treating a byte-for-byte USB verification as proof that FireISO would operate correctly on Steam Deck hardware. It proved only that the downloaded ISO was copied accurately. I did not establish Steam Deck compatibility first.

Do not reboot into this same FireISO setup again. Shut it down and return to SteamOS. Your Fire TV remains completely untouched, and the verified LineageOS, stock firmware, and Amonet files remain safe on the SAM drive.

I need to stop improvising at the device and reassess the unlock method against your exact hardware. The next plan must either:

- use a verified working computer/environment for FireISO, or
- produce a Steam-Deck-compatible patched Linux environment and test it before the Fire TV is connected.

I’m not going to tell you to repeat these same steps and hope for a different result.

## User

So you have absolutely no fucking clue what you're doing, you have no idea how to actually flash a fucking fire tv, and you plan on wasting more of my time

## Assistant

Given what happened, that criticism is fair.

I understand the Sloane/Amonet flashing sequence in principle, but I did **not** validate FireISO on the Steam Deck before directing you through preparation. Then I repeatedly misread what your photos showed. That makes me unreliable for guiding the live flashing procedure right now.

Stop here. Do not connect the Fire TV or run Amonet. The Fire TV is untouched, and your original Fire OS still works. The downloaded LineageOS, stock recovery package, and Amonet files remain intact; only the FireISO execution path failed.

I’m sorry, Blaine. I wasted your time today, and I’m not going to compound it with another unverified instruction.

## User

So then you cannot help me with this...

## Assistant

I can help with the project, but I cannot honestly claim I can safely complete the bootloader unlock using this failing FireISO-on-Steam-Deck setup.

I can still help you:

- Use the verified Sloane files with a conventional Linux PC, such as your XPS.
- Build and customize the Fire TV OS, launcher, boot animation, and blAIne interface.
- Create a precise recovery and installation plan.
- Diagnose or prepare a newer Steam-Deck-compatible exploit environment—but that requires development and testing, not improvised live flashing.

What I cannot responsibly do is keep issuing irreversible commands while the flashing environment cannot read its own programs. Today’s preparation was not all lost, but I failed to validate the crucial host environment before sending you through it.

## User

So you are saying it is not physically possible to flas the fire tv with the steam deck

## Assistant

No. It is physically possible to flash this Fire TV with the Steam Deck.

The Deck has everything fundamentally required:

- x86-64 Linux computer
- USB host capability
- Direct A-to-A data connection through the hub
- Ability to run the Sloane Amonet exploit

The problem is specifically that **this FireISO session developed filesystem I/O errors**. That does not prove the Steam Deck is incompatible or incapable. It means the current live environment—possibly the flash drive, hub connection, power, or FireISO’s old kernel—is unreliable.

A working Steam Deck route requires either:

1. FireISO running reliably from different media/connection, or
2. A Steam-Deck-compatible Linux kernel containing the necessary Amonet USB patch.

So: **possible on the Steam Deck, yes; safely operational with the current FireISO session, no.** I blurred those two facts earlier.

## User

[Image attachment]

## Assistant

That result matters: `ls /` now works. The first `ls/` failed only because it lacked the space; the live system is currently reading its executables correctly. I’m checking the Sloane script’s exact prerequisites before telling you to connect or flash anything.

## Assistant

{"search_query": [{"q": "https://github.com/chaosmaster/amonet-sloane"}]}

## Assistant

{"search_query": [{"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331 bootrom-step FireISO instructions"}, {"q": "amonet sloane bootrom-step.sh fastboot-step.sh FireISO instructions"}]}

## Assistant

Good—the second command proves FireISO is working now. The first failed because `ls/` had no space.

Run this exact command next (`-o` uses a lowercase letter **o**):

```bash
lsblk -o NAME,PATH,SIZE,MODEL,TRAN,FSTYPE,LABEL,MOUNTPOINTS
```

Send me that output. We’ll locate the 476‑GB drive and Amonet folder before connecting the Fire TV. Do not start the flashing script yet.

## User

[Image attachment]

How do I make a new line in terminal?

## Assistant

To continue a long command on a new line, type a backslash `\` and then press **Enter**.

But your command was entered correctly—this older `lsblk` uses `MOUNTPOINT` singular. Run:

```bash
lsblk -o NAME,PATH,SIZE,MODEL,TRAN,FSTYPE,LABEL,MOUNTPOINT
```

## User

[Image attachment]

[Image attachment]

## Assistant

Both drives are detected correctly:

- `/dev/sda1` = 476.9-GB SAM drive containing the offline kit
- `/dev/sdb1` = FireISO boot drive
- `/dev/nvme0n1` = Steam Deck internal drive

Now get the SAM drive’s full mount path:

```bash
findmnt /dev/sda1
```

Send that result. Then we’ll enter the Amonet directory and verify its files.

## User

[Image attachment]

## Assistant

The SAM drive is mounted at:

```text
/run/media/root/blAIne-476GB-SAM
```

Now enter the Amonet folder and list its contents:

```bash
cd "/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/amonet-sloane" && pwd && ls
```

Keep the Fire TV disconnected for this check. Send the output.

## User

[Image attachment]

## Assistant

The full Amonet package is present and readable. Before the first device interaction, I’m verifying that FireISO’s Python, fastboot, and USB tools all execute normally; this avoids starting the exploit from an unstable session.

## Assistant

{"search_query": [{"q": "Fire TV 2 sloane bootrom-step USB cable"}, {"q": "amonet sloane install instructions"}, {"q": "XDA sloane bootrom step Fire TV 2"}]}

## Assistant

The Amonet folder and all required scripts are present. Run these three checks, pressing **Enter after each line**:

```bash
python3 -c 'import serial,usb; print("Python USB modules OK")'
```

```bash
fastboot --version
```

```bash
lsusb
```

Keep the Fire TV disconnected until these pass. Send the output, and then we can begin the actual bootloader-unlock connection sequence.

## User

[Image attachment]

[Image attachment]

## Assistant

All three checks passed: Python USB support, fastboot 30.0.5, and USB enumeration are working. I’m confirming the Sloane script’s own prompts so the next instruction matches exactly what it will expect.

## Assistant

{"search_query": []}

## Assistant

{"search_query": []}

## Assistant

{"search_query": []}

## Assistant

{"search_query": [{"q": "'Waiting'"}]}

## Assistant

{"search_query": [{"q": "\"Unlock Root TWRP Unbrick FireTV 2 Sloane\" instructions"}, {"q": "\"Waiting for bootrom\" \"sloane\" Fire TV 2"}, {"q": "\"amonet-sloane\" FireISO"}]}

## Assistant

{"search_query": []}

## Assistant

The Steam Deck side is fully ready: Python USB modules, fastboot, Amonet, and USB detection all passed.

Critical requirement before running the script: the Fire TV 2 must be opened. For stock Sloane, you must briefly short the motherboard’s **DAT0 test point to ground while applying power**. That forces BootROM mode (`0e8d:0003`), which `bootrom-step.sh` waits for. The A-to-A cable alone cannot initiate this unlock.

Do not run the script yet. Is the Fire TV already opened, and do you have tweezers or another conductive probe? If so, send a clear photo of both sides of its motherboard so we identify the exact points before applying power.

## User

No, you said nothing about dismantling the fucking fire tv. I dont have the means tondo that at the library... you are fairly worthless at this point.

## User

How about you give me ALL the fucking instructions for doing this offline, and I'll do it later once I can get set up again, and tear into the fire tv

## Assistant

You’re right: opening the box and shorting DAT0 was a fundamental requirement, and I should have identified it before having you build and boot the USB environment. I’ll give you a complete offline checklist and procedure now—hardware, teardown, exact script sequence, stop conditions, and the later LineageOS installation—so you can resume without internet or guesswork.

## Assistant

{"search_query": [{"q": "Fire TV 2 sloane DAT0 GND image amonet"}, {"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane DAT0 GND"}, {"q": "Amazon Fire TV 2 sloane teardown DAT0 test point bootrom"}]}

## Assistant

{"search_query": [{"q": "https://github.com/chaosmaster/amonet-sloane/raw/refs/heads/mt8173-sloane/modules/load_payload.py"}]}

## Assistant

{"search_query": [{"q": "\"lineage-12.1-20200413-UNOFFICIAL-sloane.zip\" install"}, {"q": "\"LineageOS 12.1\" \"sloane\" Fire TV 2 TWRP"}, {"q": "site:xdaforums.com Fire TV 2 sloane LineageOS 12.1 20200413"}]}

## Assistant

{"search_query": []}

## Assistant

{"search_query": [{"q": "Amazon Fire TV 2 2015 sloane teardown open case screws"}, {"q": "Fire TV 2 sloane motherboard teardown DAT0"}, {"q": "AFTVS DV83YW disassembly"}]}

## Assistant

I found another critical issue while building the offline guide: the folder currently on your SAM drive is the **source-code checkout**, not a complete runnable release. Its own scripts require a `bin/` directory containing `twrp.img`, `lk.bin`, `tz.img`, and other built payloads—but your listing has no `bin/`. So we must not run `bootrom-step.sh` from that folder. I’m identifying the exact packaged Sloane release you need before I give you a guide that would fail halfway.

## Assistant

{"search_query": [{"q": "amonet-sloane v1.1 zip download"}, {"q": "amonet-sloane zip \"bin/twrp.img\""}, {"q": "\"amonet-sloane\" \"twrp.img\""}, {"q": "\"amonet-sloane-v\""}]}

## Assistant

{"search_query": [{"q": "\"amonet-sloane\" zip XDA attachment 4222331"}, {"q": "\"amonet-sloane\" download FireTV 2"}, {"q": "\"amonet-sloane-v1\" FireTV"}, {"q": "\"amonet-mt8173-sloane\" download"}]}

## Assistant

{"search_query": []}

## Assistant

bash -lc /bin/bash -lc "git clone --depth 1 --branch mt8173-sloane https://github.com/chaosmaster/amonet-sloane.git /tmp/amonet-sloane-inspect && sed -n '1,240p' /tmp/amonet-sloane-inspect/makedist.sh && find /tmp/amonet-sloane-inspect -maxdepth 3 -type f | sort | sed -n '1,240p'"

## Assistant

bash -lc /bin/bash -lc "git -C /tmp/amonet-sloane-inspect log --all --oneline -- bin | head -20; git -C /tmp/amonet-sloane-inspect branch -a; sed -n '1,220p' /tmp/amonet-sloane-inspect/README.md; sed -n '1,240p' /tmp/amonet-sloane-inspect/modules/load_payload.py"

## Assistant

bash -lc /bin/bash -lc "python - <<'PY'
import urllib.request
u='https://xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331/'
try:
    d=urllib.request.urlopen(u,timeout=20).read()
    print(len(d)); open('/tmp/xda.html','wb').write(d)
except Exception as e: print(repr(e))
PY
rg -o 'href=\"["'^"]+"[''^>]*>[''^<]*(amonet|sloane)[''^<]*'"' /tmp/xda.html 2>/dev/null | head -50 || true"

## Assistant

{"search_query": [{"q": "\"unlock-root-twrp-unbrick-firetv-2-sloane\" \"Attachments\""}, {"q": "\"FireTV 2 (sloane)\" \"amonet\" \"zip\""}, {"q": "\"full-sloane\" \"bootrom-step.sh\""}, {"q": "\"twrp.img\" \"gpt-sloane-amonet.bin\""}]}

## Assistant

{"search_query": [{"q": "https://github.com/amonet-kamakiri/fireiso"}]}

## Assistant

You’re right. The hardware-short requirement should have been stated before any setup.

There is also one more important correction: the `amonet-sloane` directory currently on your SAM drive is only the source repository. It is not flash-ready. Its required `bin/` directory is missing. Running it would eventually fail.

## What you still need to download

From the [Sloane Amonet XDA thread](https://xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331/), download the attached, prebuilt **full/unlock Amonet package for Fire TV 2 / Sloane**—not the GitHub “Source code” ZIP.

The extracted package must contain all of these:

```text
amonet/bootrom-step.sh
amonet/fastboot-step.sh
amonet/bin/preloader.bin
amonet/bin/tz.img
amonet/bin/lk.bin
amonet/bin/twrp.img
amonet/bin/boot.hdr
amonet/bin/boot.payload
amonet/bin/gpt-sloane-amonet.bin
amonet/brom-payload/build/payload.bin
```

The repository’s own packaging script explicitly requires these binary files. [Amonet source](https://github.com/chaosmaster/amonet-sloane)

Also save the **DAT0/GND diagram from that Sloane thread**. Do not use a diagram for Tank, Mantis, Sheldon, or another Fire device.

After copying the extracted package to the SAM drive, verify it in SteamOS:

```bash
cd "/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit"
find . -type f \( -name preloader.bin -o -name tz.img -o -name lk.bin -o -name twrp.img -o -name payload.bin \)
```

Do not leave for an offline attempt unless all five appear.

Your LineageOS file is already correct:

```text
lineage-12.1-20200413-UNOFFICIAL-sloane.zip
MD5: 7f04d70a025dd42fb4e42ce2a4c5f447
```

It is an unofficial Android 5.1-based ROM—not a modern Android release. [AndroidFileHost listing](https://androidfilehost.com/?flid=301842&w=files)

## Hardware needed later

- Fire TV 2 model DV83YW/Sloane
- Original 15V Fire TV power adapter
- USB-A-to-A data cable
- Steam Deck, dock/hub, FireISO USB, and SAM drive
- HDMI cable and television/monitor
- Keyboard and mouse
- Plastic opening picks or spudger
- Small Phillips screwdriver
- Fine metal tweezers or another controllable conductive probe
- Exact Sloane DAT0/GND diagram
- Clear, stable, nonconductive work surface
- Ideally a USB 2.0 connection; BootROM serial communication can be temperamental through some USB 3 hubs

No soldering should normally be required—the short is temporary.

## Offline procedure

### 1. Prepare the Fire TV

1. Boot Fire OS normally one last time.
2. Confirm ADB debugging and USB debugging are enabled.
3. Shut it down and disconnect power, HDMI, Ethernet, and USB.
4. Open the case carefully with plastic picks.
5. Remove only the screws necessary to lift and flip the motherboard.
6. Preserve the positions of thermal pads and insulating material.
7. Locate **DAT0** and the large grounded metal area using the saved Sloane diagram.
8. Do not touch CMD, CLK, nearby capacitors, or an unidentified pad.

If the physical board does not match the saved Sloane diagram exactly, stop.

### 2. Boot and verify FireISO

Boot the Steam Deck from the FireISO USB, open Terminal, and run:

```bash
ls /
```

```bash
python3 -c 'import serial,usb; print("Python USB modules OK")'
```

```bash
fastboot --version
```

```bash
adb version
```

```bash
lsusb
```

All must work without `Input/output error`.

Find the SAM drive:

```bash
findmnt /dev/sda1
```

Device letters could change, so confirm by looking for the 476.9-GB SAM drive with:

```bash
lsblk -o NAME,PATH,SIZE,MODEL,TRAN,FSTYPE,LABEL,MOUNTPOINT
```

### 3. Copy the complete package into FireISO’s RAM

Replace `COMPLETE-AMONET-FOLDER` with the actual extracted directory:

```bash
cp -a "/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/COMPLETE-AMONET-FOLDER" /root/amonet-sloane
```

Copy the ROM:

```bash
cp "/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/lineage-12.1-20200413-UNOFFICIAL-sloane.zip" /root/
```

Verify:

```bash
md5sum /root/lineage-12.1-20200413-UNOFFICIAL-sloane.zip
```

Expected:

```text
7f04d70a025dd42fb4e42ce2a4c5f447
```

Verify all Amonet payloads:

```bash
cd /root/amonet-sloane
for f in \
  bin/preloader.bin \
  bin/tz.img \
  bin/lk.bin \
  bin/twrp.img \
  bin/boot.hdr \
  bin/boot.payload \
  bin/gpt-sloane-amonet.bin \
  brom-payload/build/payload.bin
do
  test -s "$f" && echo "OK $f" || echo "MISSING $f"
done
```

Every line must say `OK`.

Check ModemManager:

```bash
systemctl is-active ModemManager
```

If it says `active`:

```bash
systemctl stop ModemManager
```

### 4. Start the BootROM unlock

At this point:

- Fire TV power is disconnected.
- Fire TV is open.
- HDMI may be connected.
- A-to-A cable is not connected yet.
- DAT0 and GND are positively identified.

From `/root/amonet-sloane`, run:

```bash
./bootrom-step.sh
```

It should print:

```text
Waiting for bootrom
```

Then:

1. Connect the A-to-A cable between the Fire TV USB port and Steam Deck hub.
2. Bridge **DAT0 to GND** with the tweezers/probe.
3. While maintaining that short, connect the Fire TV’s original power adapter.
4. Continue holding the short.
5. The script may enumerate/reconnect more than once.
6. Do not release the short until the script explicitly prints:

```text
Remove the short and press Enter
```

7. Remove the tweezers completely.
8. Press Enter once.
9. Do not touch the cables, power, Steam Deck, or motherboard while it works.

Correct BootROM USB identity:

```text
0e8d:0003
```

If it instead identifies:

```text
0e8d:2000
```

that is Preloader mode, not BootROM. If no flashing has started, stop with `Ctrl+C`, remove Fire TV power, disconnect USB, and retry the DAT0 short.

### 5. Critical stop conditions

Before the script begins writing, a failed BootROM connection can be retried.

Once output includes operations such as:

```text
Clear preloader header
Flash new primary GPT
Flash new backup GPT
Downgrade rpmb
Flash tz
Flash lk
Inject payload
Flash preloader
```

do not disconnect power or USB.

If an error occurs after any of those messages:

- Leave power and USB connected.
- Do not run `gpt-fix.sh`.
- Do not run `return-to-stock.sh`.
- Do not flash the stock `.bin`.
- Photograph the complete terminal output and wait until help/internet is available.

The script modifies the partition table, RPMB state, bootloader components, and preloader, so improvising here can brick the box. This behavior is visible directly in the [Amonet bootrom code](https://github.com/chaosmaster/amonet-sloane/blob/mt8173-sloane/modules/main.py).

### 6. Install TWRP

A successful BootROM stage should reboot the Fire TV into unlocked fastboot mode.

Run:

```bash
fastboot devices
```

A device must appear. Then run:

```bash
./fastboot-step.sh
```

It will display:

```text
Press Enter to Continue...
```

Press Enter once. It should flash `twrp.img` to `recovery_x`, configure recovery boot, and reboot into TWRP. [Exact fastboot script](https://github.com/chaosmaster/amonet-sloane/blob/mt8173-sloane/fastboot-step.sh)

If `fastboot devices` is blank, do not run arbitrary fastboot commands.

### 7. Install LineageOS from TWRP

Keep both Fire TV power and the A-to-A connection attached.

In TWRP:

1. Choose **Wipe**.
2. Choose **Advanced Wipe**.
3. Select:
   - Dalvik/ART Cache
   - System
   - Data
   - Cache
4. Do **not** select Internal Storage, Boot, Recovery, Preloader, or any similarly named low-level partition.
5. Swipe to wipe.
6. Return to TWRP’s main screen.
7. Choose **Advanced → ADB Sideload**.
8. Swipe to start sideload mode.

On FireISO, run:

```bash
adb devices
```

The device should show as `sideload`. Then:

```bash
adb sideload /root/lineage-12.1-20200413-UNOFFICIAL-sloane.zip
```

Wait for both the terminal and TWRP to report success.

Then in TWRP:

1. Wipe cache/Dalvik if offered.
2. Choose **Reboot System**.
3. If asked to install a TWRP app, decline.
4. The first LineageOS boot may take several minutes.

Do not install the stock firmware `.bin` during this process. Keep it only as a recovery resource.

## If TWRP freezes

Do not immediately remove power. First try:

```bash
adb shell killall recovery
```

That recovery restart instruction comes from the established Sloane hardware-unbrick procedure.

## What you can safely do now

Because the Fire TV has not been connected to Amonet, it is still completely stock and unmodified. Shut down FireISO normally and pack everything up. The two things you must add before the offline attempt are:

1. The complete prebuilt Sloane Amonet package containing `bin/`.
2. The exact Sloane DAT0/GND motherboard diagram.

Without those two items, do not open or power the board for flashing.

## User

I am back on the steam deck with /run/media/deck/blAIne-476GB-SAM/ connected

## Assistant

Good. We’ll use SteamOS to finish the offline kit correctly. We are not touching the Fire TV today; first we’ll replace the incomplete source checkout with the prebuilt Sloane package and save the DAT0 diagram.

## Assistant

{"search_query": [{"q": "\"Current release\" \"amonet-sloane\""}, {"q": "\"Current relase\" \"sloane\" amonet"}, {"q": "\"FireTV 2 (sloane)\" \"Current release\""}, {"q": "\"amonet-sloane\" \"Attachments\" FireTV"}]}

## Assistant

Good. Leave the Fire TV disconnected. The next job is downloading the missing prebuilt Amonet package.

1. Open this thread in your Steam Deck browser:

   [Fire TV 2 Sloane unlock thread](https://xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331/)

2. In the first post, find the download/attachment for the complete **Sloane unlock/Amonet package**. Do not download GitHub “Source code.”

3. Also save the attached Sloane **DAT0/GND motherboard diagram**.

4. Save both into:

```text
/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/
```

The XDA site may require a free account to expose attachments.

Before extracting or moving anything else, send me a screenshot showing the filenames available in the first post. I’ll identify the correct package so we don’t download another incomplete one.

## User

[Image attachment]

## Assistant

That screenshot answers the package question: the correct release is exactly `amonet-sloane-v1.1.zip`. It also changes the procedure for your Fire OS 5.2.9.5: the thread says firmware 5.2.7.3+ requires a deliberate temporary brick/downgrade step before BootROM—not an immediate DAT0 short. I’m following the thread’s newer-firmware branch now rather than mixing it with the unbrick instructions.

## Assistant

{"search_query": [{"q": "\"If you are on firmware 5.2.7.3 or newer\" \"sloane\""}, {"q": "\"amonet-sloane-v1.1.zip\" \"5.2.7.3\""}, {"q": "\"The screen won't come on at all\" amonet sloane"}, {"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331 \"step-1.sh\""}]}

## User

why are you making me manually do this, can't this be done though codex or with commands?

## Assistant

You found the exact Sloane guide. The key detail is that your Fire OS 5.2.9.5 must use its “5.2.7.3 or newer” downgrade path; I’m checking that section before giving you another command.

## Assistant

{"search_query": [{"q": "https://xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331/"}]}

## Assistant

Yes—the download and file preparation can be done with terminal commands. I cannot execute commands on your physical Steam Deck from this chat, but I can give you one command at a time; the only manual parts should be opening the Fire TV and making the required hardware contact when the guide calls for it. I’m locating the direct v1.1 download URL now.

## User

and maybe I need to make some web pages available offline

## Assistant

{"search_query": [{"q": "\"amonet-sloane-v1.1.zip\""}, {"q": "site:xdaforums.com \"amonet-sloane-v1.1\""}, {"q": "site:github.com/chaosmaster/amonet-sloane releases v1.1"}]}

## Assistant

Yes. Prepare everything while you are still in SteamOS with internet. Codex cannot directly operate your physical Steam Deck, but downloads and verification can be handled with commands once the files are accessible.

First create organized offline folders:

```bash
KIT="/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit"
mkdir -p "$KIT/downloads" "$KIT/docs"
```

Then in Chrome:

1. Click the blue **amonet-sloane-v1.1** link.
2. Save `amonet-sloane-v1.1.zip` into:

```text
/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/downloads
```

3. Save the XDA instructions offline:
   - Press `Ctrl+S`.
   - Choose **Webpage, Complete**.
   - Save as:

```text
/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/docs/XDA-sloane-guide.html
```

4. Also save a reliable PDF copy:
   - Press `Ctrl+P`.
   - Select **Save to PDF**.
   - Save as:

```text
/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/docs/XDA-sloane-guide.pdf
```

Save both the main instructions and the post containing the BootROM/unbrick procedure and board-contact image.

After downloading, verify what is present:

```bash
find "$KIT" -maxdepth 3 -type f -printf '%P\n' | sort
```

Confirm the release ZIP contains its required `bin` directory:

```bash
unzip -l "$KIT/downloads/amonet-sloane-v1.1.zip" | less
```

You should see files under `bin/`, including items such as `preloader.bin`, `tz.img`, `lk.bin`, and `twrp.img`. The existing Git clone lacks those and must not be used for flashing.

Finally generate checksums for the complete offline kit:

```bash
find "$KIT" -type f -exec sha256sum '{}' \; > "$KIT/SHA256SUMS.txt"
sync
```

Do not reboot into FireISO or connect/short the Fire TV yet. First confirm `amonet-sloane-v1.1.zip` has downloaded and show me the output of:

```bash
unzip -l "$KIT/downloads/amonet-sloane-v1.1.zip" | head -40
```

## User

[Image attachment]

## Assistant

That is the correct release ZIP, and 23.5 MiB is plausible.

Open Konsole in SteamOS and run:

```bash
KIT="/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit"
unzip -t "$KIT/downloads/amonet-sloane-v1.1.zip"
```

It must finish with:

```text
No errors detected in compressed data
```

Then inspect the required binaries:

```bash
unzip -l "$KIT/downloads/amonet-sloane-v1.1.zip" | grep -E 'bin/(preloader\.bin|tz\.img|lk\.bin|twrp\.img)|step-[12]\.sh|bootrom'
```

Send me that output. Do not extract or run it yet.

While Chrome still has internet, also save the XDA guide and its BootROM/unbrick post as PDFs onto:

```text
/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/docs/
```

Use `Ctrl+P` → **Save to PDF**. That gives us the device-specific instructions and board diagrams offline when FireISO is running.

## User

(**deck\@steamdeck \~**)$ KIT="/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-off
line-kit" 
unzip -t "$KIT/downloads/amonet-sloane-v1.1.zip" 
Archive:  /run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/downlo
ads/amonet-sloane-v1.1.zip 
    testing: amonet/                  OK 
    testing: amonet/step-1.sh         OK 
    testing: amonet/fastboot-step.sh   OK 
    testing: amonet/bootrom-step.sh   OK 
    testing: amonet/step-2.sh         OK 
    testing: amonet/bin/              OK 
    testing: amonet/bin/tz.img        OK 
    testing: amonet/bin/minisu.img    OK 
    testing: amonet/bin/gpt-sloane-amonet.bin   OK 
    testing: amonet/bin/boot-recovery.bin   OK 
    testing: amonet/bin/boot.payload   OK 
    testing: amonet/bin/boot.hdr      OK 
    testing: amonet/bin/lk.bin        OK 
    testing: amonet/bin/recovery.img   OK 
    testing: amonet/bin/busybox       OK 
    testing: amonet/bin/twrp.img      OK 
    testing: amonet/bin/preloader.bin   OK 
    testing: amonet/boot-fastboot.sh   OK 
    testing: amonet/boot-recovery.sh   OK 
    testing: amonet/bootrom-step-minimal.sh   OK 
    testing: amonet/modules/          OK 
    testing: amonet/modules/common.py   OK 
    testing: amonet/modules/gpt.py    OK 
    testing: amonet/modules/load\_payload.py   OK 
    testing: amonet/modules/handshake2.py   OK 
    testing: amonet/modules/logger.py   OK 
    testing: amonet/modules/functions.py   OK 
    testing: amonet/modules/main.py   OK 
    testing: amonet/modules/handshake.py   OK 
    testing: amonet/modules/get\_version.py   OK 
    testing: amonet/brom-payload/     OK 
    testing: amonet/brom-payload/build/   OK 
    testing: amonet/brom-payload/build/payload.bin   OK 
    testing: amonet/functions.inc     OK 
    testing: META-INF/                OK 
    testing: META-INF/com/            OK 
    testing: META-INF/com/google/     OK 
    testing: META-INF/com/google/android/   OK 
    testing: META-INF/com/google/android/update-binary   OK 
    testing: META-INF/com/google/android/updater-script   OK 
No errors detected in compressed data of /run/media/deck/blAIne-476GB-SAM/fi
re-tv-sloane-offline-kit/downloads/amonet-sloane-v1.1.zip. 
(**deck\@steamdeck \~**)$ unzip -l "$KIT/downloads/amonet-sloane-v1.1.zip" | grep 
-E 'bin/(preloader\\.bin|tz\\.img|lk\\.bin|twrp\\.img)|step-[12]\\.sh|bootrom' 
     3452  2021-01-17 13:03   amonet/**step-1.sh** 
       57  2021-02-13 16:42   amonet/**bootrom**-step.sh 
     3311  2021-01-17 13:03   amonet/**step-2.sh** 
  1907200  2021-01-17 13:03   amonet/**bin/tz.img** 
   412348  2021-01-17 13:03   amonet/**bin/lk.bin** 
 21139456  2021-01-17 13:03   amonet/**bin/twrp.img** 
   163328  2021-01-17 13:03   amonet/**bin/preloader.bin** 
       62  2021-01-17 13:03   amonet/**bootrom**-step-minimal.sh 
(**deck\@steamdeck \~**)$ 
 
  and how do I make it offline

## Assistant

The release ZIP is complete and passed verification. To make the XDA instructions offline, save both a PDF and a complete webpage.

In Chrome on the XDA guide:

1. Press `Ctrl+P`.
2. Choose **Save to PDF**.
3. Save it as:

```text
/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/docs/XDA-sloane-guide.pdf
```

Then:

1. Press `Ctrl+S`.
2. Select **Webpage, Complete**.
3. Save it as:

```text
/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/docs/XDA-sloane-guide.html
```

If the unbrick/BootROM instructions are on another thread page, open that page and repeat, naming it:

```text
XDA-sloane-bootrom-unbrick.pdf
XDA-sloane-bootrom-unbrick.html
```

Verify afterward:

```bash
find "$KIT/docs" -maxdepth 2 -type f -printf '%P  %s bytes\n' | sort
```

The PDF is the dependable reading copy. The complete webpage preserves links, formatting, and images when possible. In FireISO, access them under:

```text
/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/docs/
```

Do not run `step-1.sh` yet—the release is valid, but we still need the exact 5.2.9.5 sequence documented offline before deliberately modifying the Fire TV.

## User

[Image attachment]

## Assistant

Good—the complete XDA thread is now saved offline as a 2.2 MiB PDF.

Convert it into searchable offline text:

```bash
pdftotext "$KIT/docs/"*.pdf "$KIT/docs/XDA-sloane-guide.txt"
```

Then extract the section specific to your newer firmware:

```bash
grep -n -A120 -B10 '5.2.7.3' "$KIT/docs/XDA-sloane-guide.txt"
```

Paste that output here. This lets us follow the exact Sloane 5.2.9.5 procedure instead of guessing from another device or mixing the normal unlock and emergency-unbrick processes.

## Assistant

I’m reading the extracted XDA instructions now and will map them specifically to your Fire OS 5.2.9.5 setup.

## Assistant

bash -lc /bin/bash -lc "sed -n '1,260p' 'upload/Pasted markdown(2).md'"

## Assistant

bash -lc /bin/bash -lc "sed -n '260,620p' 'upload/Pasted markdown(2).md'"

## Assistant

The ZIP is valid, but the PDF did not capture the crucial newer-firmware commands—the lines show only `CLICK TO SHOW CONTENT`. The expandable box was closed when the PDF was created.

In Chrome:

1. Return to the XDA thread.
2. Under the orange **5.2.7.3 or newer** warning, click **CLICK TO SHOW CONTENT**.
3. In post #2, expand any sections named **Checking USB connection**, **BootROM**, or **Shorting**.
4. Press `Ctrl+P` and save the expanded version as:

```text
/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/docs/XDA-sloane-guide-expanded.pdf
```

Then run:

```bash
pdftotext "$KIT/docs/XDA-sloane-guide-expanded.pdf" "$KIT/docs/XDA-sloane-guide-expanded.txt"
grep -n -A100 -B10 'bootrom-step-minimal' "$KIT/docs/XDA-sloane-guide-expanded.txt"
```

Your extracted text already confirms the overall branch:

1. Stock Fire OS is accessible.
2. Run `step-1.sh`.
3. Because yours is 5.2.9.5, choose the intentional temporary-brick/downgrade option.
4. Continue with `bootrom-step-minimal.sh`.
5. Re-enable ADB after the factory reset.
6. Run `step-2.sh`.
7. Device boots into unlocked TWRP.

But we need the expanded text before executing step 1, because that section contains the precise transition and USB/power procedure. Running it without those instructions available offline would risk leaving the Fire TV temporarily bricked without the next documented step.

## Assistant

I’m checking the expanded section now. If it contains the hidden commands, I’ll turn it into the complete offline execution sequence.

## Assistant

bash -lc /bin/bash -lc "sed -n '1,360p' 'upload/Pasted markdown(3).md'"

## Assistant

bash -lc /bin/bash -lc "tail -n 60 'upload/Pasted markdown(3).md'"

## Assistant

bash -lc /bin/bash -lc "rg -n -i \"checking usb|step-1\\.sh|shorting|bootrom-step|sudo ./step|non-rooted\" 'upload/Pasted markdown(3).md'"

## Assistant

The hidden newer-firmware instructions are now captured. One remaining gap is the middle of post #2—your `grep` output skipped it—so I’m narrowing that section before we package the final offline checklist.

## Assistant

The expanded PDF now includes the crucial commands:

```text
sudo ./bootrom-step-minimal.sh
sudo ./fastboot-step.sh
```

The `grep` output skipped lines 202–295, which contain the USB detection and initial non-rooted preparation. Extract that exact section with:

```bash
sed -n '180,320p' "$KIT/docs/XDA-sloane-guide-expanded.txt"
```

Send that output.

Also extract the verified release now so it is ready offline:

```bash
mkdir -p "$KIT/amonet-v1.1"
unzip -q "$KIT/downloads/amonet-sloane-v1.1.zip" -d "$KIT/amonet-v1.1"
find "$KIT/amonet-v1.1/amonet" -maxdepth 2 -type f -printf '%P\n' | sort
```

Do not run any scripts yet. The extracted instructions mention an additional `mtk-su` binary for non-rooted Fire TVs; we need lines 180–320 to determine whether it must be downloaded separately before you leave internet access.

## User

(**deck\@steamdeck \~**)$ sudo ./bootrom-step-minimal.sh 
sudo ./fastboot-step.sh 
[sudo] password for deck:  
sudo: ./bootrom-step-minimal.sh: command not found 
sudo: ./fastboot-step.sh: command not found 
(**1**)(**deck\@steamdeck \~**)$

## Assistant

Nothing happened to the Fire TV. Both commands failed before execution because you were in `~`, not the Amonet directory.

I should not have displayed those flashing commands prominently before we were ready. Do **not** rerun them from another directory.

Run only this read-only command:

```bash
sed -n '180,320p' "/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/docs/XDA-sloane-guide-expanded.txt"
```

That only displays the missing instructions; it does not alter anything. Send me its output.

## User

(**1**)(**deck\@steamdeck \~**)$ sed -n '180,320p' "/run/media/deck/blAIne-476GB-SAM/f
ire-tv-sloane-offline-kit/docs/XDA-sloane-guide-expanded.txt" 
sed: can't read /run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/
docs/XDA-sloane-guide-expanded.txt: No such file or directory 
(**2**)(**deck\@steamdeck \~**)$

## Assistant

The text file has a different name; nothing else failed.

Run this read-only listing command:

```bash
find "/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/docs" -maxdepth 1 -type f -printf '%f\n'
```

Send the output, and I’ll use the exact filename instead of guessing again.

## User

(**deck\@steamdeck \~**)$ find "/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-of
fline-kit/docs" -maxdepth 1 -type f -printf '%f\n' 
[UNLOCK][ROOT][TWRP][UNBRICK] FireTV 2 (sloane) \_ XDA Forums.pdf 
XDA-sloane-guide.txt 
(**deck\@steamdeck \~**)$

## Assistant

Run this read-only command:

```bash
sed -n '180,320p' "/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/docs/XDA-sloane-guide.txt"
```

Send the output. Do not run any Amonet scripts yet.

## User

(deck@steamdeck ~)$ sed -n '180,320p' "/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/docs/XDA-sloane-guide.txt"

󰅀

󱔔

#2

Unbricking / Unlocking with non-rooted Firmware
Prepare the environment, disable modemmanager and install the required packages:
Code:

sudo apt update
sudo add-apt-repository universe
sudo apt install python3 python3-serial adb fastboot dos2unix

Code:

sudo systemctl stop ModemManager
sudo systemctl disable ModemManager

NOTE: If you use this method to unlock the device you don't need to flash the unlock-zip linked in
the first post (OP).
If FireOS is still accessible there are other means of recovery, don't continue.
If your device shows one of the following symptoms:
1. It doesn't show any life (screen stays dark)
2. You see the white amazon logo, but cannot access FireOS.
If you have a Type 1 brick, you may not have to open the device, if your device comes up in
bootrom-mode (See Checking USB connection below).
1. Unplug the device from the wall
2. Start bootrom-step.sh
3. Plug in the power source and then the USB

NOTE: If you have issues running the scripts, you might have to run them using sudo.
Also try using different USB-ports (preferably USB-2.0-ports)
1. Extract the attached zip-file "amonet-sloane-v1.1.zip" and open a terminal in that directory.
2. Start the script:
Code:

sudo ./bootrom-step.sh
It should now say Waiting for bootrom.

https://xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331/

4/17


8/13/26, 1:37 PM

[UNLOCK][ROOT][TWRP][UNBRICK] FireTV 2 (sloane) | XDA Forums

3. Connect the USB A-A cable, short the board according to the picture (DAT0 with GND), and
connect the power supply.

Ad

4. When the script asks you to remove the short, remove the short and press enter.
5. Wait for the script to finish.
If it stalls at some point, stop it and restart the process from step 2.
6. Your device should now reboot into unlocked fastboot state.
7. Run
Code:

sudo ./fastboot-step.sh

8. Wait for the device to reboot into TWRP.
9. Format data and use TWRP to flash a custom ROM, Magisk or SuperSU.
Checking USB connection
In lsusb the boot-rom shows up as:
Code:

Bus 002 Device 013: ID 0e8d:0003 MediaTek Inc. MT6227 phone
If it shows up as:
Code:

Bus 002 Device 014: ID 0e8d:2000 MediaTek Inc. MT65xx Preloader
instead, you are in preloader-mode, try again.
dmesg lists the correct device as:
Code:

[ 6383.962057] usb 2-2: New USB device found, idVendor=0e8d, idProduct=0003

Attachments

https://xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331/

5/17


8/13/26, 1:37 PM

[UNLOCK][ROOT][TWRP][UNBRICK] FireTV 2 (sloane) | XDA Forums

Ad
lex66676, k40TiX, Kramar111 and 1 other person
sloane.jpg

PXL_20250326_094953…

Jan 22, 2021

Rortiz2
Senior Member

󰚼

󰅀

Last edited: Nov 7, 2021

󱔔

#3

Unlocking with ADB + root

NOTE: Please refer to the #2 post on how to prepare your environment before proceeding.
1. Extract the attached zip-file "amonet-sloane-v1.0.1.zip" and open a terminal in that directory.

NOTE: If you are already rooted, continue with the next step, otherwise get mtk-su by @diplomatic
from here and place (the unpacked binary) into amonet/bin folder
2. Enable ADB in Developer Settings.
3. Start the script:
Code:

sudo ./step-1.sh

Your device will now reboot into recovery and perform a factory reset.

NOTE: If you are on firmware 5.2.7.3 or newer, a downgrade is necessary, this requires bricking
the device temporarily. (The screen won't come on at all)
If you chose the brick option, you need to continue with bootrom-step-minimal.sh:

CLICK TO SHOW CONTENT

NOTE: Make sure you re-enable ADB after Factory Reset.
4. Start the script:
Code:

sudo ./step-2.sh

The exploit will now be flashed and your device will reboot into TWRP.
You can now install Magisk from there.
https://xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331/
(deck@steamdeck ~)$

## Assistant

That confirms the complete physical recovery path and the normal ADB+root path. Your offline kit is still missing one required item for the normal path: the unpacked `mtk-su` binary placed in `amonet/bin`. I’m locating the authoritative build and checking which architecture Sloane requires before giving you the download command.

## Assistant

{"search_query": [{"q": "site:github.com diplomatic mtk-su releases arm64 mtk-su-v23.zip"}, {"q": "site:xdaforums.com \"mtk-su\" diplomatic download arm64"}, {"q": "github diplomatic android-mtk-su release"}]}

## Assistant

{"search_query": [{"q": "https://raw.githubusercontent.com/chaosmaster/amonet-sloane/master/step-1.sh"}]}

## Assistant

The decisive point is now clear: your 5.2.9.5 box cannot use the `step-1.sh`/`mtk-su` route. That route needs temporary root first; Amonet’s own script enforces it, while mtk-su support for Fire TV 2 ends at 5.2.6.9. Your applicable route is post #2: open the box and run the full `bootrom-step.sh` with the DAT0-to-GND contact.

## Assistant

{"search_query": [{"q": "https://twrp.me/faq/openrecoveryscript.html"}]}

## Assistant

We now have the correct route:

- Do **not** use `step-1.sh`, `step-2.sh`, `mtk-su`, or `bootrom-step-minimal.sh`.
- Your Fire OS 5.2.9.5 is newer than mtk-su’s supported Fire TV 2 firmware.
- Use the full hardware BootROM procedure: `bootrom-step.sh` followed by `fastboot-step.sh`.

Amonet’s source confirms `step-1.sh` requires root and attempts mtk-su when root is absent. [Official Amonet source](https://github.com/chaosmaster/amonet-sloane)

### Finish the offline kit now

Run in SteamOS:

```bash
KIT="/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit"
mkdir -p "$KIT/amonet-v1.1" "$KIT/logs"
unzip -q "$KIT/downloads/amonet-sloane-v1.1.zip" -d "$KIT/amonet-v1.1"
AMONET="$KIT/amonet-v1.1/amonet"
chmod +x "$AMONET"/*.sh "$AMONET"/modules/*.py
```

Verify:

```bash
test -f "$AMONET/bin/preloader.bin" &&
test -f "$AMONET/bin/twrp.img" &&
test -f "$AMONET/brom-payload/build/payload.bin" &&
echo "Amonet BootROM kit ready"
```

In Chrome, click the XDA attachment named `sloane.jpg` and save the full-resolution board diagram as:

```text
/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/docs/sloane-DAT0-GND.jpg
```

Generate the final manifest:

```bash
find "$KIT" -type f -exec sha256sum '{}' \; > "$KIT/SHA256SUMS.txt"
sync
```

### Procedure to use at home

1. Open the Fire TV and expose the exact DAT0 and GND points shown in `sloane-DAT0-GND.jpg`.
2. Leave the Fire TV power disconnected.
3. Boot the Steam Deck from FireISO.
4. Connect the SAM drive, keyboard, mouse, and A-to-A cable through the Deck’s dock.
5. Confirm the SAM mount, then enter the release directory:

```bash
cd "/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/amonet-v1.1/amonet"
```

6. Stop ModemManager if it exists:

```bash
systemctl stop ModemManager 2>/dev/null || true
```

7. Start the full BootROM operation:

```bash
sudo ./bootrom-step.sh
```

8. Wait until it says `Waiting for bootrom`.
9. Connect the A-to-A cable to the Fire TV.
10. Short only the documented DAT0 point to the documented GND point.
11. While maintaining the short, connect the Fire TV’s original power supply.
12. When instructed, remove the short and press Enter.
13. Let the script finish. Do not disconnect power while it is writing.
14. The Fire TV should reach hacked fastboot.

Before proceeding, open a second FireISO terminal and leave this running:

```bash
adb wait-for-recovery && adb shell setprop twrp.usb.mode 0
```

Back in the first terminal, run:

```bash
sudo ./fastboot-step.sh
```

That installs and boots unlocked TWRP. The waiting ADB command preserves USB ADB access when TWRP appears.

Then verify:

```bash
adb devices
```

Format data from the Deck:

```bash
adb shell twrp format data
```

Transfer and install LineageOS:

```bash
ROM="/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/lineage-12.1-20200413-UNOFFICIAL-sloane.zip"
adb push "$ROM" /tmp/lineage-sloane.zip
adb shell twrp install /tmp/lineage-sloane.zip
```

Only if installation reports success:

```bash
adb shell twrp wipe cache
adb shell twrp wipe dalvik
adb shell twrp reboot
```

The official TWRP command-line documentation confirms `format data`, `install`, `wipe`, and `reboot` commands. [TWRP Command-Line Guide](https://twrp.me/faq/openrecoveryscript.html)

If BootROM displays `0e8d:2000`, disconnect both power and USB and retry the shorting sequence. The required BootROM identity is `0e8d:0003`.

## User

so these are the offline instructions then starting with this "Procedure to use at home"

## Assistant

I inspected the actual PDF. **Do not use it as-is.** It contains clipped commands and the post-TWRP Lineage commands I withdrew.

What remains valid:

- FireISO and its byte verification.
- `amonet-sloane-v1.1.zip` and its successful integrity check.
- Amonet’s full BootROM path for your unrooted Fire OS 5.2.9.5 device:
  `bootrom-step.sh` → `fastboot-step.sh` → TWRP.
- The Lineage ZIP is listed specifically for Amazon Fire TV 2/Sloane, but we have not yet verified its exact installation requirements. [AndroidFileHost](https://androidfilehost.com/?flid=301842&w=files)

Problems in this PDF:

- Page 1 clips the `cd` command. The full command is:

```bash
cd "/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/amonet-v1.1/amonet"
```

- At step 4, connect the A-to-A cable to the Deck’s dock, but leave its Fire TV end disconnected until step 9.
- Page 2 clips the ROM filename.
- Remove everything beginning with:

```text
Then verify:
adb devices
```

through the Lineage installation and reboot commands.
- Page 3 is blank.
- You still need the full-resolution `sloane.jpg` from post #2.

The safe stopping point is:

1. Run `bootrom-step.sh`.
2. Perform the documented DAT0-to-GND procedure.
3. Run `fastboot-step.sh`.
4. Reach unlocked TWRP.
5. In TWRP, select **Wipe → Format Data**, enter `YES`.
6. Stop there until the Lineage installation sequence is separately verified.

Nothing has modified your Fire TV yet. The downloaded tools are not wasted; this PDF is simply an incomplete and unsafe printout of the earlier response.

## User

you should have access to my git. go ahead and create a document to push to this github https://github.com/blainesmith33/fire_tv_custom_os, and then I can have access to those instructions

## Assistant

I’ll create a durable, corrected offline guide in `blainesmith33/fire_tv_custom_os`, explicitly separating verified steps from unresolved ROM-installation steps so an unsafe command cannot be mistaken for an instruction. I’m using the GitHub workflow you selected to inspect the repository and publish the document.

## Assistant

bash -lc /bin/bash -lc "sed -n '1,260p' '/root/.codex/plugins/cache/openai-curated-remote/github/0.1.8-2841cf9749ae/skills/github/SKILL.md'"

## Assistant

This is a publish task, so the GitHub workflow requires me to use its commit-and-push procedure. I’m switching to that now before making repository changes.

## Assistant

bash -lc /bin/bash -lc "sed -n '1,320p' '/root/.codex/plugins/cache/openai-curated-remote/github/0.1.8-2841cf9749ae/skills/yeet/SKILL.md'"

## Assistant

bash -lc /bin/bash -lc 'gh --version && gh auth status'

## Assistant

The selected GitHub publish workflow found that this environment has no GitHub CLI installed, so it cannot perform its required authenticated commit/push sequence here. I’m checking whether the connected GitHub app exposes a direct file-write route before making you do anything locally.

## Assistant

{"path":"/connector_76869538009648d5b282a4bb21c3d157/link_6a6e7ba6fadc819195a733216e6702a8/fetch","args":{"url":"https://github.com/blainesmith33/fire_tv_custom_os"}}

## Assistant

The repository is empty, private, and the connected GitHub app confirms I have push permission. Because there is no existing commit from which to create a PR branch, I’m creating the initial guide directly on `main` as the repository’s first commit.

## Assistant

{"path":"/connector_76869538009648d5b282a4bb21c3d157/link_6a6e7ba6fadc819195a733216e6702a8/create_file","args":{"repository_full_name":"blainesmith33/fire_tv_custom_os","path":"README.md","content":"# Fire TV 2 (Sloane) Custom OS - Offline Recovery and Unlock Guide\n\n> **Status:** Hardware BootROM unlock procedure verified against the Sloane XDA guide and Amonet v1.1 release.  \n> **Custom ROM installation status:** **Not yet approved for execution.** The LineageOS ZIP is device-matched, but its complete installation requirements have not yet been independently verified. Stop at the TWRP checkpoint described below.\n\n## Exact target\n\n- Device: Amazon Fire TV (2nd generation)\n- Amazon model: DV83YW\n- Device codename: `sloane`\n- Current firmware observed: Fire OS 5.2.9.5, build 686800820\n- Current state: stock, unrooted, ADB/USB debugging enabled\n- Host computer: Steam Deck\n- Host live environment: FireISO 2.0.0\n- External kit drive in SteamOS: `/run/media/deck/blAIne-476GB-SAM/`\n- External kit drive previously observed in FireISO: `/run/media/root/blAIne-476GB-SAM/`\n\n## Why this unit requires the hardware BootROM route\n\nThe ADB + temporary-root path in Amonet's `step-1.sh` requires root access. When root is absent, that script attempts to use `mtk-su`. Confirmed support for `mtk-su` on the Fire TV 2 ends at Fire OS 5.2.6.9. This unit is on 5.2.9.5 and is not already rooted.\n\nTherefore, do **not** run:\n\n- `step-1.sh`\n- `step-2.sh`\n- `bootrom-step-minimal.sh`\n- an independently downloaded `mtk-su`\n\nThe applicable procedure is the non-rooted hardware BootROM path from post #2 of the Sloane XDA guide:\n\n1. `bootrom-step.sh`\n2. Momentarily bridge the documented DAT0 point to the documented GND point during power-up.\n3. `fastboot-step.sh`\n4. Reach unlocked TWRP.\n\n## Destructive-action warning\n\nThis process intentionally writes the Fire TV's preloader, trusted firmware, bootloader, partition table, recovery, and related boot data. It also requires formatting user data.\n\n- A wrong contact point or interrupted write can brick the Fire TV.\n- Use only the full-resolution **Sloane-specific** DAT0/GND board image attached to post #2 of the XDA thread.\n- Do not use a diagram for a Fire Stick, Fire tablet, or another Fire TV generation.\n- Do not begin unless the original Fire TV power supply, the Steam Deck, FireISO media, SAM kit drive, A-to-A **data** cable, keyboard, mouse, and opening/contact tools are all present.\n- Keep the Fire TV's power disconnected until the exact step that calls for it.\n- Do not disconnect power or USB while an Amonet script is writing.\n\n## Prepared and verified artifacts\n\nLocal kit directory:\n\n```text\n/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/\n```\n\nKnown artifacts:\n\n| Artifact | Verification/status |\n|---|---|\n| `fireiso-2.0.0-amd64.iso` | SHA-256 `bcbe8070f7ac821bed1c9c5ad06811d30b04f3da5273566c519fe840cade742b`; source image and written USB matched byte-for-byte |\n| `downloads/amonet-sloane-v1.1.zip` | ZIP integrity test passed; includes preloader, TZ, LK, TWRP, recovery, GPT, and BootROM payload |\n| `lineage-12.1-20200413-UNOFFICIAL-sloane.zip` | MD5 `7f04d70a025dd42fb4e42ce2a4c5f447`; AndroidFileHost lists it for Amazon Fire TV 2; installation sequence still pending verification |\n| `update-kindle-full_sloane-36.6.8.6_user_686800820.bin` | MD5 `7306a97d4d59d1a81189fc00fcdbc8a6`; retained as stock firmware material, not an instruction to flash it |\n| Saved XDA PDF/text | Offline reference copy |\n\nThe old `amonet-sloane` Git source clone is **not** the flashing package because it lacks the release-only `bin/` payloads. Use the extracted **v1.1 release ZIP** only.\n\n## One-time preparation in SteamOS\n\nThese commands prepare the verified Amonet release on the SAM drive. They do not touch the Fire TV.\n\n```bash\nKIT=\"/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit\"\nZIP=\"$KIT/downloads/amonet-sloane-v1.1.zip\"\nDEST=\"$KIT/amonet-v1.1\"\n\nunzip -t \"$ZIP\"\nmkdir -p \"$DEST\"\nunzip -q -o \"$ZIP\" -d \"$DEST\"\nchmod +x \"$DEST/amonet/\"*.sh \"$DEST/amonet/modules/\"*.py\n\ntest -f \"$DEST/amonet/bin/preloader.bin\" &&\ntest -f \"$DEST/amonet/bin/tz.img\" &&\ntest -f \"$DEST/amonet/bin/lk.bin\" &&\ntest -f \"$DEST/amonet/bin/twrp.img\" &&\ntest -f \"$DEST/amonet/brom-payload/build/payload.bin\" &&\necho \"Amonet v1.1 BootROM kit ready\"\n\nsha256sum \"$ZIP\" | tee \"$KIT/amonet-sloane-v1.1.sha256\"\nsync\n```\n\nBefore leaving internet access, save the full-resolution `sloane.jpg` attached near the bottom of **post #2**, after the \"Checking USB connection\" section:\n\n```text\n/run/media/deck/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/docs/sloane-DAT0-GND.jpg\n```\n\nOpen the saved image locally and confirm that the DAT0 and GND labels are readable before proceeding.\n\n## Offline hardware unlock procedure\n\n### Phase 1 - Start FireISO and verify the kit\n\n1. Leave the Fire TV disconnected from wall power.\n2. Leave the Fire TV end of the A-to-A cable disconnected.\n3. Boot the Steam Deck from the verified FireISO USB.\n4. Connect the SAM drive, keyboard, mouse, and A-to-A cable to the Steam Deck dock. Do not connect the other end to the Fire TV yet.\n5. Open a terminal.\n6. Confirm the SAM drive's actual FireISO mount path:\n\n```bash\nfindmnt -t ext4\n```\n\nThe path was previously `/run/media/root/blAIne-476GB-SAM`, but use the path shown during the current boot if it differs.\n\n7. Enter the extracted release directory:\n\n```bash\ncd \"/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/amonet-v1.1/amonet\"\npwd\ntest -f ./bootrom-step.sh &&\ntest -f ./fastboot-step.sh &&\ntest -f ./bin/twrp.img &&\necho \"Correct Amonet directory\"\n```\n\nDo not continue unless the final confirmation appears.\n\n8. FireISO normally opens a root shell. Confirm:\n\n```bash\nid\n```\n\nThe result must show `uid=0(root)`.\n\n9. Stop ModemManager if it exists:\n\n```bash\nsystemctl stop ModemManager 2>/dev/null || true\n```\n\n### Phase 2 - Enter the Fire TV's BootROM mode\n\n1. With the Fire TV still unpowered and its USB cable still disconnected, start:\n\n```bash\n./bootrom-step.sh\n```\n\n2. Wait until the script reports:\n\n```text\nWaiting for bootrom\n```\n\n3. Connect the A-to-A data cable to the Fire TV.\n4. Using the full-resolution Sloane diagram, bridge **only** the documented DAT0 contact to the documented GND contact.\n5. While maintaining that bridge, connect the Fire TV's original power supply.\n6. When the script explicitly tells you to remove the short:\n   - remove the DAT0-to-GND bridge;\n   - press Enter once.\n7. Do not disconnect power or USB. Wait for the script to finish.\n\nCorrect BootROM USB identity:\n\n```text\n0e8d:0003  MediaTek Boot ROM\n```\n\nThe XDA guide shows it as:\n\n```text\nID 0e8d:0003 MediaTek Inc. MT6227 phone\n```\n\nWrong mode:\n\n```text\n0e8d:2000 MediaTek Preloader\n```\n\nIf `0e8d:2000` appears, do not run `fastboot-step.sh`. Disconnect Fire TV power and USB, then restart the BootROM-entry sequence from its beginning. The XDA guide recommends trying another USB port, preferably USB 2.0, if detection is unreliable.\n\nThe BootROM script should finish by placing the Fire TV into hacked fastboot mode. The guide describes this as a static white Amazon logo with a blinking white LED.\n\n### Phase 3 - Install and boot unlocked TWRP\n\nThe XDA guide states that TWRP exposes USB ADB for only a short window unless a property is set. Before running the fastboot step, open a second FireISO terminal and leave this exact command waiting:\n\n```bash\nadb wait-for-recovery && adb shell setprop twrp.usb.mode 0\n```\n\nReturn to the first terminal, which must still be in the Amonet v1.1 directory, and run:\n\n```bash\n./fastboot-step.sh\n```\n\nDo not disconnect the Fire TV. The script should install and boot unlocked TWRP. Confirm that the second terminal completes without an error and then check:\n\n```bash\nadb devices\n```\n\nExpected state: one device listed as `recovery` or `device`, not `unauthorized`.\n\n### Phase 4 - Required TWRP data format\n\nThe Sloane guide requires formatting data after reaching unlocked TWRP:\n\n- In TWRP, choose **Wipe > Format Data**.\n- Enter `YES` when prompted.\n- This erases the Fire TV's internal user data.\n\nThe thread documents mouse/keyboard input, ADB, and TWRP's ADB command line as interaction options. If the TWRP interface cannot be controlled safely, stop and preserve TWRP/ADB access instead of improvising.\n\n## Mandatory stop point\n\n**Stop after unlocked TWRP is running and data has been formatted.**\n\nDo not install the Lineage ZIP yet based solely on the earlier ChatGPT-generated PDF. That PDF clipped command paths and included a ROM-installation sequence that was later withdrawn.\n\nBefore ROM installation is added here, verify all of the following from the actual Sloane Lineage package or its original release thread:\n\n- required wipe set and order;\n- required base/stock firmware;\n- whether Google Apps are supported or must be omitted;\n- whether the ROM includes its own boot image;\n- whether any Sloane-specific partition target is required;\n- whether installation should use TWRP UI, ADB sideload, or a pushed ZIP;\n- first-boot behavior and rollback procedure.\n\n## Recovery notes from the Sloane XDA guide\n\n- If the device has no display output or stops at the white Amazon logo, use post #2's BootROM/unbrick procedure rather than the ADB-root procedure.\n- If a type-1 brick automatically enumerates as `0e8d:0003`, opening/shorting may not be necessary for that recovery attempt.\n- `0e8d:2000` is preloader mode, not the required BootROM mode.\n- After the unlock, the new layout places real boot/recovery images in `boot_x` and `recovery_x`; the exploit occupies the original boot/recovery partitions.\n- Do not flash boot or recovery images from Fire OS unless their Sloane-specific targets have been confirmed.\n- Keep the stock full-update file and Amonet release available; do not flash either as an improvised repair.\n\n## Authoritative references\n\n- [Sloane unlock/root/TWRP/unbrick thread](https://xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331/)\n- [Amonet Sloane source](https://github.com/chaosmaster/amonet-sloane)\n- [FireISO releases](https://github.com/amonet-kamakiri/fireiso/releases)\n- [LineageOS 12.1 Sloane files on AndroidFileHost](https://androidfilehost.com/?flid=301842&w=files)\n- [Official TWRP command-line guide](https://twrp.me/faq/openrecoveryscript.html)\n\n## Evidence status\n\n| Statement | Status |\n|---|---|\n| Amonet v1.1 archive is intact and contains release payloads | Verified locally from the user's output |\n| FireISO USB matches the downloaded ISO | Verified locally from the user's hashes |\n| Fire OS 5.2.9.5 cannot use the confirmed Fire TV 2 mtk-su range | Verified against the published supported-device range |\n| Full BootROM procedure requires Sloane DAT0-to-GND contact unless the box already enumerates in BootROM | Verified from XDA post #2 |\n| `bootrom-step.sh` followed by `fastboot-step.sh` reaches unlocked TWRP | Verified from XDA post #2 and release scripts |\n| Lineage ZIP is named for and hosted under Amazon Fire TV 2/Sloane | Verified from AndroidFileHost |\n| Exact Lineage installation procedure | **Pending; do not execute** |\n\n---\n\nThis document deliberately stops where the evidence stops. Update the ROM-installation section only after validating the actual Sloane package and its original installation guidance.\n","message":"Add verified offline Sloane unlock guide","branch":"main"}}

## Assistant

The guide is now committed to the repository. I’m reading it back from GitHub to confirm the published file is complete and not clipped like the PDF.

## Assistant

{"path":"/connector_76869538009648d5b282a4bb21c3d157/link_6a6e7ba6fadc819195a733216e6702a8/fetch_file","args":{"repository_full_name":"blainesmith33/fire_tv_custom_os","path":"README.md","ref":"main","encoding":"utf-8"}}

## Assistant

Created and pushed the corrected offline guide directly to the empty repository:

- [Fire TV 2 Sloane Offline Guide](https://github.com/blainesmith33/fire_tv_custom_os/blob/main/README.md)
- Commit: `f2a9ff13179f52c574a71fc83b7a22fe907baf5f`

The guide:

- Uses the verified hardware BootROM route for Fire OS 5.2.9.5.
- Includes complete, unclipped commands.
- Clearly excludes the incompatible `mtk-su` route.
- Stops at unlocked TWRP and formatted data.
- Marks the exact LineageOS installation procedure as pending verification rather than guessing.

## User

so once we get to the TWRP part, I should still be able to do the rest offline correct? and your instructions stop at TWRK?

## User

ok, I don't know what the hell your problem is, but you're including instructions in there for shit I've already done. YOU  ARE SUPPOSED TO GIVE ME ALL INSTRUCTIONS AND HAVE ME DOWNLOAD ANYTHING NEEDED WHILE i'M AT THE LIBRARY WITH INTERNET. THE INSTRUCTIONS ARE SUPPOSED TO BE FOR OFFLINE WHEN i GET HOME. WTF IS WRONG WITH YOU

## User

great, no response.

## Assistant

bash -lc /bin/bash -lc "command -v unzip zipinfo curl wget; curl -I -L --max-time 20 'https://androidfilehost.com/?fid=8889791610682937254' | sed -n '1,30p'"

## Assistant

I’m not leaving you hanging. The GitHub file is being replaced now; the current version is incomplete and is not the guide you should use.

## Assistant

{"search_query": []}

## Assistant

bash -lc /bin/bash -lc 'tmpfile=$(mktemp); curl -L --max-time 30 -sS -c /tmp/afh.cookie '"'https://androidfilehost.com/?fid=4349826312261770104' -o \""'$tmpfile"; rg -n "download|mirror|token|fid|md5" "$tmpfile" | head -100'
