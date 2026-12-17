# ULTIMATE FOOTBALL 27 — UE5 Starter Prototype (PC + Mobile roadmap)

ഈ ZIP ഒരു **Unreal Engine 5.5 C++ starter project** ആണ്; complete commercial football game അല്ല. Source code Unreal Editor-ൽ compile/test ചെയ്തിട്ടില്ല.

## നിലവിലെ prototype
- Basic football pitch and markings
- Primitive player placeholders, 11v11 spawn setup
- Basic ball physics, pass/shoot/kick hooks
- Simple goalkeeper and field-player AI
- Goal detection, debug score and timer
- Placeholder stadium stands/crowd/floodlights

## Controls (current prototype)
- W/A/S/D — Move
- Mouse — Camera
- Q — Pass
- Left Mouse Button — Shoot
- Space — Kick

## Setup
1. Unreal Engine 5.5 install ചെയ്യുക.
2. Visual Studio 2022 + Game development with C++ workload install ചെയ്യുക.
3. ZIP extract ചെയ്ത് `UltimateFootball27.uproject` തുറക്കുക.
4. Project files generate ചെയ്ത് compile ചെയ്യുക.
5. Compile errors വന്നാൽ error text/screenshot പരിശോധിച്ച് fix ചെയ്യണം.

## PC + Mobile
Windows PC ആണ് ഇപ്പോഴത്തെ prototype test target. Android folders, asset slots, and optimization roadmap ഉൾപ്പെടുത്തിയിട്ടുണ്ട്; Android touch controls, packaging, and device testing ഇനിയും നടപ്പാക്കിയിട്ടില്ല. Android support verified എന്ന് കരുതരുത്.

## Feature plan
`UF27_FEATURE_ROADMAP_MALAYALAM.md` തുറക്കുക. അതിൽ pitch/grass/nets/stadium/crowd/LED/floodlights/day-night, player faces/kits/boots, gameplay, animations, commentary, referee/VAR, weather/replay, broadcast camera, controller, PC graphics settings, mobile optimization എന്നിവയുടെ production plan ഉണ്ട്.

## Realistic assets
Content folders ഇപ്പോൾ ശൂന്യമായ asset slots ആണ്. Realistic footballer meshes, facial details, hair physics, kits, boots, motion-captured animations, stadium/crowd assets എന്നിവ പ്രത്യേകം സൃഷ്ടിക്കുകയോ ശരിയായ license ഉള്ള assets ഉപയോഗിക്കുകയോ വേണം. EA-യുടെ proprietary assets/logos/code അനുമതിയില്ലാതെ ഉപയോഗിക്കരുത്.
