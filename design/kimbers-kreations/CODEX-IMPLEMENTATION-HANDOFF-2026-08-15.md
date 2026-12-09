# Kimbers Kreations — Codex implementation handoff

Status: **ARTISTIC PREPRODUCTION COMPLETE; IMPLEMENTATION AUTHORIZED**
Owner approval: Blaine
Final visual approval date: 2026-08-15

## Retrieval authority

- Repository: `blainesmith33/blAIne_av_studio`
- Handoff branch: `agent/kimbers-kreations-final-visual-handoff-20260815`
- Working area: `design/kimbers-kreations/`
- This file and the Frame 7/8 assets on this branch supersede stale sequence and end-state wording in older handoff text.
- Do not merge this handoff branch into `main` unless Blaine separately authorizes that integration.

## Approved final assets

### Frame 7 — transitional state

- Path: `design/kimbers-kreations/storyboard/07-clean-lettering-particle-transition-approved.png`
- Status: approved
- Dimensions: 1672 × 941
- SHA-256: `982458d08728cedba23bb4ff506ab2a8d5d7cc8e87a608d7f7cda2b7ccd46cac`
- Purpose: temporary mixed transition toward the final state.
- Finished strokes stay clean; never apply the rejected charged/supercharged-letter surface treatment.
- Particles are transitional only and must resolve completely by Frame 8.

### Frame 8 — authoritative final visual target

- Path: `design/kimbers-kreations/storyboard/08-final-billowy-cloud-wordmark-approved.png`
- Status: approved final image
- Dimensions: 1672 × 941
- SHA-256: `61e2bdeca29b76c7fb5ef142094978be1d3b617854260c83894755aa219cf449`
- This is the exact artistic destination Kimberly/Blaine approved.

Locked Frame 8 appearance:

- Exact phrase: **Kimbers Kreations**
- Crisp, smooth, continuous pale ice-blue Allure-style calligraphy.
- No visible particles in the final letters.
- No electricity crawling on, outlining, or permanently charging the letters.
- Dark, desaturated midnight-blue background; not bright cobalt and not a black tunnel.
- Clouds use broad, soft, large volumetric billows with fewer dominant lobes. Avoid the rejected dense repeated small-puff “broccoli/cauliflower” texture.
- Cloud layout remains open and sweeping around the central wordmark.
- Environmental arcs originate visibly on completed lettering and terminate on clouds.
- Environmental arcs are royal blue or royal purple.
- Only a tight localized patch at the exact cloud-contact endpoint illuminates; do not illuminate an entire cloud bank.
- The approved still captures active arcs. In animation their timing, origin, destination, shape, and color remain irregular.

## Global visual treatment — applies to the entire animation

This is an explicit owner clarification recorded after the final image approval and it supersedes the brighter/background and small-puff cloud appearance visible in earlier storyboard images:

- The **entire animation**, beginning with Frame 1 and continuing through writing, transition, finished hold, fade/loop, website intro, and website idle loop, uses the dark, desaturated midnight-blue background established by approved Frame 8.
- The **entire animation** uses the broad, soft, large-billow cloud treatment established by approved Frame 8.
- Do not begin with a bright blue sky and do not allow earlier stages to use dense repeated small “broccoli/cauliflower” puffs.
- Earlier approved storyboard images remain authoritative for chronological events, cloud-motion direction, lettering progress, arc behavior, and composition intent—but not for any brighter sky or denser small-puff cloud rendering that conflicts with Frame 8.
- Cloud motion must therefore interpolate among broad volumetric masses while maintaining the darker atmosphere from start to finish.

## Sequence rules

- Continue cloud movement through every chronological stage; each frame advances toward Frame 8 rather than drifting into a dark enclosed tunnel.
- Writing arcs exist only at the live pen/canvas contact point and extinguish immediately behind it.
- Completed lettering remains clean throughout.
- Letter-to-cloud arcs are a separate environmental effect. Both endpoints must be visually valid: completed letter stroke to nearby cloud.
- Frame 7 particles are temporary; the final result is crisp lettering, not particle lettering.
- During the finished hold, environmental arcs continue until the cinematic version fades out.
- Preserve conservative 7–10% Sony-TV overscan safety for essential lettering and meaningful effects.

## Required implementation

Build the real deterministic generator using the existing blAIne AV Studio foundation. Do not animate or upscale the approved PNGs as the final renderer. Use them as authoritative visual checkpoints.

Implement one shared timeline/rendering system with these deliverables:

1. **Cinematic / wallpaper output**
   - Clouds advance, the phrase is written, particles resolve into clean lettering, then the finished electrical scene holds.
   - Random letter-to-cloud arcs continue during the hold until the intended fade-out or approved wallpaper loop behavior.
   - Primary target: 1920 × 1080, 30 FPS, H.264 MP4, no audio, hardware-decode friendly for the XPS 13 9360 / Sony TV.
   - Production master may use higher resolution/frame rate where practical.

2. **Website intro**
   - Plays the cloud movement and one-time writing sequence.
   - Ends on the exact first visual state of the website idle loop.
   - Never fades to black.
   - Export WebM/VP9 plus MP4/H.264 fallback.

3. **Website idle loop**
   - Holds the crisp completed lettering indefinitely.
   - Keeps subtle ambient cloud motion.
   - Continues irregular royal-blue/royal-purple letter-to-cloud arcs.
   - Restricts illumination to localized cloud-contact areas.
   - First and last frames must match seamlessly.
   - No disappearance, rewrite, black fade, charged-letter effect, or visible final particles.
   - Export WebM/VP9 plus MP4/H.264 fallback.

## Implementation gates

Before coding, read the current `README.md`, `DECISIONS.md`, `STORYBOARD.md`, and `concept-manifest.json`, then inspect all approved storyboard PNGs at native resolution. Treat this handoff's final-state corrections as authoritative wherever older documents conflict.

Implementation must preserve:

- exact spelling and authoritative Allure geometry
- clean antialiasing and thin legibility
- deterministic fixed-step export
- no dropped frames, clipping, banding, or obvious compression artifacts
- cloud motion continuity
- safe margins
- exact arc endpoint and localized illumination rules
- separate website intro and seamless perpetual idle loop

## Codex next action

Retrieve this branch, verify both Frame 7 and Frame 8 hashes, inspect the existing renderer, and produce an implementation plan tied to the current codebase. Then implement and validate the generator and required exports without reopening approved artistic decisions. Preserve work on a new implementation branch and do not merge to `main` without Blaine's explicit authorization.
