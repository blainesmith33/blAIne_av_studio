# Offline Flash Instructions

- Conversation ID: `6a7e32f2-f3c8-83e8-9723-d94a526cbc89`
- Exported: 2026-08-25T21:31:22.376Z
- Scope: human-visible user/assistant messages on the active conversation branch
- Raw source: matching .raw.json archive produced from the same captured payload

---

## User

you are struggling to produce anything viable in the last chat. I think the memory is overloaded. I want you to check the file you created here https://github.com/blainesmith33/fire_tv_custom_os, and figure out what you put for the instructions. you should not have anything in the instructions that I need to do now while I'm at the library. the instructions should include ALL OFFLINE instructions I need to flash my fire-tv. INCLUDING any TWRK steps I need to follow

## User

but I want you to put the new instructions into this repo

## Assistant

You’re right: the repository should contain one complete at-home procedure, beginning only after you leave the library and continuing through TWRP, the LineageOS flash, first boot, and recovery steps. I’m using the GitHub workflow to inspect the actual repository contents, replace the incomplete guide, and publish the corrected version to that repo. I’m also checking the prior Fire TV context first so I don’t repeat the same mistake.

## Assistant

bash -lc /bin/bash -lc "sed -n '1,240p' /root/.codex/skills/oai/personal-context/SKILL.md"

## Assistant

The task is clearly a publish workflow, so the GitHub rules route this through the commit-and-push procedure. Before changing anything, I’m retrieving the repository’s current file list and exact guide text so the correction is based on what is actually there—not on a reconstructed memory of it.

## Assistant

bash -lc /bin/bash -lc "sed -n '1,320p' /root/.codex/plugins/cache/openai-curated-remote/github/0.1.8-2841cf9749ae/skills/yeet/SKILL.md"

## Assistant

{"path":"/connector_openai_personal_context/implicit_link::connector_openai_personal_context/search","args":{"query":"The user wants me to correct and publish the offline flashing instructions in GitHub repository blainesmith33/fire_tv_custom_os. Retrieve the exact prior decisions and state for this Fire TV Sloane project: what has already been completed at the library, the verified offline-kit filenames and locations, the device/model/firmware assumptions, and what the promised at-home instructions were supposed to include\u2014especially every TWRP and LineageOS step. This is needed to avoid including preparation tasks they already completed or omitting post-TWRP steps again."}}

## User

https://github.com/blainesmith33/blAIne_av_studio

## Assistant

{"path":"/connector_76869538009648d5b282a4bb21c3d157/link_6a6e7ba6fadc819195a733216e6702a8/get_repo","args":{"repository_full_name":"blainesmith33/fire_tv_custom_os"}}

## Assistant

Got it—the destination is now `blainesmith33/blAIne_av_studio`. I’ll place the corrected Fire TV offline guide there, not publish the replacement to `fire_tv_custom_os`. I’m checking this repository’s structure first so the guide lands in an appropriate path without disturbing the AV Studio files.

## Assistant

{"path":"/connector_76869538009648d5b282a4bb21c3d157/link_6a6e7ba6fadc819195a733216e6702a8/search","args":{"repository_name":"blainesmith33/blAIne_av_studio","query":"docs","topn":20}}

## Assistant

The old guide’s exact failure is confirmed: it includes library preparation and then imposes a mandatory stop after formatting `/data`. I’m now validating the missing ROM-installation sequence against the Sloane unlock thread, the Amonet package, and the original LineageOS release material before I write the replacement. This is the part that must be precise because it changes internal partitions.

## Assistant

{"search_query": [{"q": "site:xdaforums.com Fire TV 2 sloane LineageOS 12.1 20200413 install TWRP"}, {"q": "site:xdaforums.com \"lineage-12.1-20200413-UNOFFICIAL-sloane.zip\""}, {"q": "site:github.com/chaosmaster/amonet-sloane bootrom-step.sh fastboot-step.sh"}, {"q": "site:xdaforums.com \"Unlock, Root, TWRP, Unbrick FireTV 2 (sloane)\""}]}

## Assistant

{"search_query": []}

## Assistant

{"search_query": [{"q": "\"lineage-12.1-20200413-UNOFFICIAL-sloane.zip\" \"wipe\""}, {"q": "\"LineageOS 12.1 for Fire TV 2\" \"Install\" \"TWRP\""}, {"q": "\"Fire TV 2\" \"twrp install\" \"lineage-12.1\""}, {"q": "\"lineage-12.1-20200413\" \"sloane\" \"format data\""}]}

## Assistant

{"search_query": [{"q": "site:xdaforums.com/t/rom-unofficial-5-lineageos-12-1-for-fire-tv-2-sloane.4016981 \"Installation\""}, {"q": "site:xdaforums.com/t/rom-unofficial-5-lineageos-12-1-for-fire-tv-2-sloane.4016981 \"Wipe data, system and cache\""}, {"q": "site:xdaforums.com/t/rom-unofficial-5-lineageos-12-1-for-fire-tv-2-sloane.4016981 \"GAPPs\""}, {"q": "site:xdaforums.com/t/rom-unofficial-5-lineageos-12-1-for-fire-tv-2-sloane.4016981 \"known issues\""}]}

## Assistant

{"search_query": [{"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331/ \"bootrom-step.sh\""}, {"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331/ \"adb wait-for-recovery\""}, {"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331/ \"fastboot-step.sh\""}, {"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331/ \"Format Data\""}]}

## Assistant

{"search_query": [{"q": "\"Checking USB connection\" \"FireTV 2\" bootrom"}, {"q": "\"0e8d:0003\" \"sloane\" \"bootrom-step.sh\""}, {"q": "\"0e8d:2000\" \"sloane\" BootROM"}, {"q": "\"twrp.usb.mode 0\" \"sloane\""}]}

## Assistant

{"search_query": [{"q": "https://raw.githubusercontent.com/chaosmaster/amonet-sloane/mt8173-sloane/bootrom-step.sh"}]}

## Assistant

{"path":"/connector_76869538009648d5b282a4bb21c3d157/link_6a6e7ba6fadc819195a733216e6702a8/fetch_file","args":{"repository_full_name":"chaosmaster/amonet-sloane","path":"bootrom-step.sh","ref":"mt8173-sloane","encoding":"utf-8"}}

## Assistant

{"path":"/connector_76869538009648d5b282a4bb21c3d157/link_6a6e7ba6fadc819195a733216e6702a8/fetch_file","args":{"repository_full_name":"chaosmaster/amonet-sloane","path":"boot-recovery.sh","ref":"mt8173-sloane","encoding":"utf-8"}}

## Assistant

{"search_query": [{"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331 \"boot-recovery.sh\""}, {"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331 \"boot-fastboot.sh\""}, {"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331 \"FACTORYM\""}, {"q": "site:xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331 \"killall recovery\""}]}

## Assistant

The validated installation path is now complete: the Sloane Lineage release instructions require wiping data, system, and cache, then flashing the ROM; TWRP’s supported command line provides the exact `format data`, `wipe`, `install`, and `reboot` operations. I’m drafting a single at-home-only guide with the verified local paths and explicit failure branches. It will contain no downloading, copying from the internet, archive setup, or “stop at TWRP” section.

## Assistant

bash -lc apply_patch

## Assistant

bash -lc /bin/bash -lc "wc -l fire-tv-sloane-complete-offline-flash.md && rg -n \"Mandatory stop|Not yet approved|pending verification|Before leaving|download|unzip|mkdir -p \\\"\\"'$DEST'"\\\"\" fire-tv-sloane-complete-offline-flash.md && sed -n '1,80p' fire-tv-sloane-complete-offline-flash.md && sed -n '200,360p' fire-tv-sloane-complete-offline-flash.md"

## Assistant

I’m publishing exactly one new file to `blainesmith33/blAIne_av_studio` on `main`: `docs/fire-tv-sloane-complete-offline-flash.md`. No AV Studio source files or existing documentation will be changed. The guide has seven continuous parts through successful LineageOS first boot, plus offline recovery branches.

## Assistant

bash -lc /bin/bash -lc "sed -n '1,420p' fire-tv-sloane-complete-offline-flash.md"

## Assistant

{"path":"/connector_76869538009648d5b282a4bb21c3d157/link_6a6e7ba6fadc819195a733216e6702a8/create_file","args":{"repository_full_name":"blainesmith33/blAIne_av_studio","branch":"main","path":"docs/fire-tv-sloane-complete-offline-flash.md","message":"Add complete offline Fire TV Sloane flash guide","content":"# Fire TV 2 (Sloane) \u2014 Complete Offline Flash Procedure\n\n> **This procedure begins at home, after all library/internet preparation is complete.**\n> Everything below is performed offline. Do not download, copy, extract, or prepare\n> anything else before starting this document.\n\nThis guide covers the entire remaining job: open the Fire TV, enter BootROM with the\nDAT0-to-GND short, install the Amonet unlock and TWRP, format and wipe the required\npartitions, install LineageOS 12.1, and complete the first boot.\n\n## Exact device and prepared files\n\n- Device: Amazon Fire TV 2 (2015), model `DV83YW`\n- Codename: `sloane` / `AFTVS`\n- Observed firmware: Fire OS 5.2.9.5, build 686800820\n- Host: Steam Deck booted into the already-written FireISO 2.0.0 USB\n- Offline-kit drive: `blAIne-476GB-SAM`\n- FireISO kit path previously observed:\n  `/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit`\n- Amonet directory:\n  `/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/amonet-v1.1/amonet`\n- ROM:\n  `/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit/lineage-12.1-20200413-UNOFFICIAL-sloane.zip`\n\nThe kit, release payloads, ROM, stock firmware file, FireISO image, and offline XDA\nreference were prepared and verified before this procedure. The stock firmware file is\nnot flashed during this installation.\n\n## Do not improvise\n\n- This guide is only for the Fire TV 2 named `sloane`. Do not use it on a Fire Stick,\n  Fire tablet, or another Fire TV generation.\n- Use only the saved full-resolution Sloane board image to identify DAT0 and GND. Do not\n  guess from a different device's diagram.\n- Do not run `step-1.sh`, `step-2.sh`, or `bootrom-step-minimal.sh`. Fire OS 5.2.9.5\n  requires the full hardware BootROM path used below.\n- Do not run `return-to-stock.sh` and do not flash the saved Amazon `.bin` as part of\n  this procedure.\n- Never disconnect power or USB while an Amonet or TWRP write is in progress.\n- Never short any point except the documented Sloane DAT0 point to the documented GND\n  point.\n- Do not reboot after wiping `system` until the LineageOS installation succeeds.\n\n## Hardware needed at home\n\n- Fire TV 2 and its original power supply\n- TV/monitor and HDMI cable\n- Steam Deck and dock\n- Prepared FireISO USB\n- Prepared `blAIne-476GB-SAM` drive\n- USB A-to-A **data** cable\n- Keyboard and mouse for the Steam Deck\n- Nonconductive opening tools\n- Fine conductive tweezers or another precise contact tool for the temporary short\n- The saved Sloane DAT0/GND image in the offline kit\n\n## Part 1 \u2014 Open the Fire TV and arrange the equipment\n\n1. Disconnect the Fire TV from wall power.\n2. Disconnect the A-to-A cable from the Fire TV.\n3. Open the Fire TV carefully and expose the motherboard as shown in the saved Sloane\n   reference. Flip or position the board exactly as required to reach the documented\n   DAT0 and GND contacts.\n4. Connect HDMI from the Fire TV to the TV/monitor.\n5. Keep the original Fire TV power supply unplugged.\n6. Keep the Fire TV end of the A-to-A cable disconnected.\n7. Boot the Steam Deck from the prepared FireISO USB.\n8. Connect the SAM drive, keyboard, mouse, and host end of the A-to-A cable to the Steam\n   Deck dock.\n9. Open a terminal in FireISO.\n\n## Part 2 \u2014 Enter the prepared Amonet directory\n\nFireISO previously mounted the SAM drive under `/run/media/root`. Enter the exact\nprepared directory:\n\n```bash\nKIT=\"/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit\"\nAMONET=\"$KIT/amonet-v1.1/amonet\"\nROM=\"$KIT/lineage-12.1-20200413-UNOFFICIAL-sloane.zip\"\n\ncd \"$AMONET\"\ntest -f ./bootrom-step.sh &&\ntest -f ./fastboot-step.sh &&\ntest -f ./bin/twrp.img &&\ntest -f \"$ROM\" &&\necho \"Offline flash files found\"\n```\n\nDo not continue unless the final line says:\n\n```text\nOffline flash files found\n```\n\nIf the SAM drive mounted at a different path, use `findmnt` to read its current mount\npath and replace only the `/run/media/root/blAIne-476GB-SAM` portion of `KIT`. Do not\nchange the directory or filenames below it.\n\nConfirm that the terminal is running as root:\n\n```bash\nid\n```\n\nThe output must include `uid=0(root)`. Then stop ModemManager if it is present:\n\n```bash\nsystemctl stop ModemManager 2>/dev/null || true\n```\n\n## Part 3 \u2014 Run the hardware BootROM unlock\n\nAt the start of this part:\n\n- Fire TV wall power is disconnected.\n- Fire TV end of the A-to-A cable is disconnected.\n- HDMI is connected.\n- The motherboard is exposed and the exact Sloane DAT0 and GND points are visible.\n\n1. In the FireISO terminal, from the prepared Amonet directory, run:\n\n   ```bash\n   ./bootrom-step.sh\n   ```\n\n2. Wait. Do not connect the Fire TV yet. Continue only when the script displays:\n\n   ```text\n   Waiting for bootrom\n   ```\n\n3. Connect the A-to-A data cable to the Fire TV.\n4. Place the conductive tool so it bridges only the documented Sloane DAT0 contact to\n   the documented GND contact.\n5. Keep that bridge in place and connect the Fire TV's original power supply.\n6. Watch the terminal. When the script explicitly tells you to remove the short:\n\n   - remove the conductive tool completely;\n   - confirm that DAT0 is no longer touching GND;\n   - press Enter once.\n\n7. Keep power, HDMI, and USB connected. Wait for `bootrom-step.sh` to finish.\n\nThe correct BootROM USB identity is:\n\n```text\n0e8d:0003  MediaTek Boot ROM\n```\n\nSome tools describe the same ID as:\n\n```text\n0e8d:0003  MediaTek Inc. MT6227 phone\n```\n\nIf the terminal or `lsusb` instead shows:\n\n```text\n0e8d:2000  MediaTek Preloader\n```\n\nthe short did not produce BootROM mode. Do **not** run `fastboot-step.sh`. Disconnect\nFire TV wall power and the A-to-A cable, then repeat Part 3 from step 1. If detection is\nunreliable, use a USB 2.0 port on the dock if one is available.\n\nWhen the BootROM script succeeds, the Fire TV should enter hacked fastboot. The Sloane\nguide describes a static white Amazon logo with a blinking white LED at this stage.\n\n## Part 4 \u2014 Install and boot TWRP\n\nTWRP on Sloane exposes USB ADB only briefly unless its USB property is set. Prepare the\nADB command before rebooting into TWRP.\n\n1. Open a second FireISO terminal.\n2. In the second terminal, run this exact command and leave it waiting:\n\n   ```bash\n   adb wait-for-recovery && adb shell setprop twrp.usb.mode 0\n   ```\n\n3. Return to the first terminal. Confirm it is still in the Amonet directory:\n\n   ```bash\n   cd \"$AMONET\"\n   ```\n\n4. Run:\n\n   ```bash\n   ./fastboot-step.sh\n   ```\n\n5. The script displays `Press Enter to Continue...`. Press Enter once.\n6. Do not disconnect anything. The script flashes `twrp.img` to `recovery_x`, writes\n   the recovery boot request to `MISC`, and reboots the Fire TV into TWRP.\n7. Wait for the command in the second terminal to finish without an error.\n8. In the second terminal, verify the recovery connection:\n\n   ```bash\n   adb devices\n   ```\n\nOne device must be listed as `recovery` or `device`. It must not say `unauthorized`.\n\nIf TWRP displays a prompt asking whether to allow modifications, allow modifications.\nThe rest of this guide uses ADB and does not require navigating TWRP with a mouse.\n\n## Part 5 \u2014 Format and wipe the required partitions in TWRP\n\nThese commands erase the Fire TV's existing user data and operating system. They are\nrequired for the clean LineageOS installation.\n\nRun the following commands in the second FireISO terminal, one at a time. Wait for each\ncommand to complete successfully before running the next:\n\n```bash\nadb shell twrp format data\nadb shell twrp wipe system\nadb shell twrp wipe cache\nadb shell twrp wipe dalvik\n```\n\nThe LineageOS Sloane installation instructions require wiping data, system, and cache.\n`format data` performs the required data format; the Dalvik wipe removes the old runtime\ncache as an additional clean-install step.\n\nDo not reboot now. There is no bootable operating system after `system` is wiped.\n\n## Part 6 \u2014 Copy and install LineageOS 12.1\n\nKeep the same second terminal open. Re-establish the variables if it does not already\nhave them:\n\n```bash\nKIT=\"/run/media/root/blAIne-476GB-SAM/fire-tv-sloane-offline-kit\"\nROM=\"$KIT/lineage-12.1-20200413-UNOFFICIAL-sloane.zip\"\n```\n\nMount the newly formatted data partition and create its internal-storage directory:\n\n```bash\nadb shell twrp mount /data\nadb shell mkdir -p /data/media/0\n```\n\nCopy the verified LineageOS ZIP from the SAM drive into the Fire TV:\n\n```bash\nadb push \"$ROM\" /data/media/0/lineage-12.1-20200413-UNOFFICIAL-sloane.zip\n```\n\nWait until `adb push` reports completion. Then install it:\n\n```bash\nadb shell twrp install /data/media/0/lineage-12.1-20200413-UNOFFICIAL-sloane.zip\n```\n\nDo not continue unless TWRP reports that the ZIP installed successfully. If the install\nreports an error, remain in TWRP and use the failure section below. Do not reboot into\nan empty or partially written system.\n\nThe prepared kit contains the verified LineageOS ROM, not a separately verified GApps\npackage. LineageOS can boot without GApps. Do not add or flash an unverified GApps ZIP\nduring this offline procedure.\n\n## Part 7 \u2014 Clear the new caches and boot LineageOS\n\nAfter the ROM installation succeeds, run:\n\n```bash\nadb shell twrp wipe cache\nadb shell twrp wipe dalvik\nadb shell twrp reboot\n```\n\nThe Fire TV should leave TWRP and boot LineageOS. Keep HDMI and the original power supply\nconnected. The first boot can remain on the boot animation for several minutes while\nAndroid builds its data and caches. Allow up to 15 minutes before treating the first\nboot as failed; do not interrupt it merely because it is slower than a normal boot.\n\nWhen the LineageOS setup screen appears, the custom OS flash is complete. If the Fire TV\nremote is not connected, hold its **Home** button for about 10 seconds to place it into\npairing mode. A USB keyboard can also be connected after the host A-to-A cable is no\nlonger needed.\n\n## Failure and recovery paths\n\n### `bootrom-step.sh` remains at `Waiting for bootrom`\n\n- Confirm Fire TV wall power was disconnected before the attempt.\n- Disconnect wall power and USB.\n- Recheck the saved Sloane image and exact DAT0/GND contacts.\n- Repeat Part 3. Do not move the short to another point.\n\n### USB shows `0e8d:2000`\n\nThis is preloader mode, not BootROM mode. Disconnect wall power and USB and repeat the\nDAT0-to-GND entry sequence. Do not proceed to `fastboot-step.sh`.\n\n### Amonet explicitly reports a corrupt GPT\n\nOnly if Amonet itself reports a GPT problem, remain in the prepared Amonet directory and\nrun:\n\n```bash\n./gpt-fix.sh\n```\n\nDo not run `gpt-fix.sh` as a routine step. After it succeeds, restart the BootROM sequence\nfrom Part 3.\n\n### TWRP freezes but ADB still works\n\nDo not unplug the Fire TV while recovery is active. Restart the recovery process with:\n\n```bash\nadb shell killall recovery\nadb wait-for-recovery && adb shell setprop twrp.usb.mode 0\n```\n\nThen verify `adb devices` before resuming the interrupted TWRP step.\n\n### The LineageOS ZIP fails to install\n\nDo not reboot. Keep TWRP running and check that the complete file is present:\n\n```bash\nadb shell ls -lh /data/media/0/lineage-12.1-20200413-UNOFFICIAL-sloane.zip\n```\n\nIf the file is missing or `adb push` did not complete, mount `/data`, push the same\nverified ZIP again, and rerun the `twrp install` command. If TWRP reports an assertion,\npartition, or ZIP-integrity error, stop without rebooting and record the exact message;\ndo not flash the stock `.bin` or another device's ROM as a substitute.\n\n### LineageOS does not reach setup after 15 minutes\n\n1. Give the first boot a full 15 minutes.\n2. If it remains at the same logo or repeatedly restarts, force recovery using the\n   prepared Amonet tools:\n\n   - keep the A-to-A cable connected to the Steam Deck;\n   - disconnect Fire TV wall power;\n   - in FireISO, enter the Amonet directory and run `./boot-recovery.sh`;\n   - reconnect the original Fire TV power supply while the script waits;\n   - start the ADB recovery keeper again:\n\n     ```bash\n     adb wait-for-recovery && adb shell setprop twrp.usb.mode 0\n     ```\n\n3. Once `adb devices` shows recovery, repeat Parts 5 through 7 using the same verified\n   LineageOS ZIP.\n4. If `boot-recovery.sh` cannot reach recovery, run `./boot-fastboot.sh` during a power\n   cycle and then rerun `./fastboot-step.sh`. If neither handshake path responds, return\n   to the full hardware BootROM sequence in Part 3.\n\n## Completion checklist\n\nThe flash is complete only when all of the following are true:\n\n- `bootrom-step.sh` completed in true BootROM mode (`0e8d:0003`).\n- `fastboot-step.sh` installed and booted TWRP.\n- TWRP ADB remained available.\n- Data was formatted and system, cache, and Dalvik were wiped.\n- `lineage-12.1-20200413-UNOFFICIAL-sloane.zip` installed successfully.\n- Cache and Dalvik were wiped after installation.\n- The Fire TV rebooted and reached the LineageOS setup screen.\n\n## Sources used to validate this offline sequence\n\n- Sloane unlock, root, TWRP, and unbrick thread:\n  <https://xdaforums.com/t/unlock-root-twrp-unbrick-firetv-2-sloane.4222331/>\n- Amonet Sloane implementation:\n  <https://github.com/chaosmaster/amonet-sloane>\n- Original LineageOS 12.1 Sloane release thread:\n  <https://xdaforums.com/t/rom-unofficial-5-lineageos-12-1-for-fire-tv-2-sloane.4016981/>\n- Verified Sloane LineageOS build listing:\n  <https://androidfilehost.com/?fid=4349826312261770104>\n- TWRP command-line reference:\n  <https://twrp.me/faq/openrecoveryscript.html>\n"}}

## Assistant

The file is now committed to `main`. I’m doing the final remote verification from GitHub itself—checking that the published copy contains the TWRP format/wipe/install/reboot commands and no leftover “stop at TWRP” or library-preparation language.

## Assistant

{"path":"/connector_76869538009648d5b282a4bb21c3d157/link_6a6e7ba6fadc819195a733216e6702a8/fetch_commit","args":{"repo_full_name":"blainesmith33/blAIne_av_studio","commit_sha":"c2ed613d380c049af53b6baaac98dfa2a9daad90"}}

## Assistant

Published directly to `blAIne_av_studio/main`:

- [Complete offline Fire TV Sloane flashing guide](https://github.com/blainesmith33/blAIne_av_studio/blob/main/docs/fire-tv-sloane-complete-offline-flash.md)
- [Commit c2ed613](https://github.com/blainesmith33/blAIne_av_studio/commit/c2ed613d380c049af53b6baaac98dfa2a9daad90)

It now covers the complete at-home process:

- Hardware BootROM short
- Amonet unlock
- `fastboot-step.sh`
- TWRP access
- Data format and required wipes
- LineageOS transfer and installation
- Cache/Dalvik cleanup
- First boot
- Offline failure and recovery paths

It contains no library preparation and no “stop at TWRP” instruction. The `fire_tv_custom_os` repository was not changed.
