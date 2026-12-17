# UF27 — PC + Mobile Feature Roadmap (Malayalam)

## ലക്ഷ്യം
ഒരു original football simulation game: Windows PC-യും Android mobile-ഉം ലക്ഷ്യമാക്കി. Unreal Engine 5 project-നെ ഘട്ടംഘട്ടമായി വികസിപ്പിക്കാനുള്ള production plan ആണ് ഈ document. ഇത് ഒരു feature-complete game അല്ല; ഈ ZIP-ൽ ചില അടിസ്ഥാന prototype systems മാത്രമാണ് ഉള്ളത്.

## നിലവിലെ prototype-ൽ ഉള്ളത്
- അടിസ്ഥാന pitch geometry/marking placeholders, goal frame placeholders
- 11-player-per-team spawning ശ്രമം (AI വളരെ ലളിതം)
- basic ball physics impulse
- simple goalkeeper lateral tracking
- goal-line crossing score update, debug scoreboard/match timer
- basic pass/shoot/kick input hooks
- primitive stand/crowd placeholders, simple floodlight placeholders

## ഇപ്പോഴും പൂർത്തിയാകാത്തത്
താഴെയുള്ള വലിയ production features-ന് യഥാർത്ഥ assets, Blueprints/Animation Blueprints, gameplay systems, UI, audio, device testing എന്നിവ വേണം. ഈ ZIP-ൽ ഇവയെല്ലാം ready-made ആയി ഇല്ല.

## 1. Pitch, stadium and environment
- Accurate pitch dimensions, touchlines, goal/penalty boxes, centre circle, corner arcs
- PBR grass material, grass variation, wear/marks, LODs
- Correct goalposts, crossbar, net mesh + net physics/animation
- Stadium seating, roof, tunnels, benches, LED advertising boards
- Crowd mesh instances, animation loops, reactions to goals/chances
- Floodlight rigs, exposure and shadows
- Day / evening / night lighting presets
- Weather: clear, rain, wet pitch, fog; performance-aware effects

## 2. Player appearance and kits
- Licensed or original high-quality footballer meshes
- Realistic face topology, skin materials/details, hair and hair physics
- Correct body proportions and player-specific silhouettes
- Home/away/keeper kits, fabric materials, numbers, badges and boots
- LODs, texture streaming and platform-specific material quality
- Avoid real player likenesses, club marks and kits unless properly licensed.

## 3. Football gameplay
- Ball: mass, friction, spin, bounce, air drag and ground interaction tuning
- Passing: short, long, through pass; receiver selection and pass assistance
- Shooting: power, curve, accuracy, weak-foot variation and goalkeeper response
- Dribbling: close control, skill moves, first touch and ball shielding
- Defending: jockeying, marking, standing tackle, sliding tackle
- Goalkeeper: positioning, reaction, diving, catching, parrying and distribution
- AI: formations, roles, support runs, defensive shape, pressing and transitions
- Collision: player capsules, safe contact response, ball-player contact
- Stamina: sprint drain, recovery, fatigue effect on movement/accuracy

## 4. Animation library
1. Idle, walk, jog, run and sprint
2. Acceleration, deceleration, turns and direction changes
3. Short/long pass and through-ball actions
4. Shot types, volleys and first-time shots
5. Heading and jumping
6. Slide, tackle, block and interception
7. Goalkeeper set, dive left/right, catch, punch and get-up
8. Goal celebrations and team reactions
9. Non-graphic injury pause and recovery/get-up animations
10. Player-specific animation sets and animation blending

Animations require a rigged skeleton, retargeting, Animation Blueprint, blend spaces and montages. Animation hooks in the C++ prototype do not provide finished animations by themselves.

## 5. Match presentation and audio
- Commentary system with event triggers and licensed/original voice recordings
- Crowd ambience, chants and goal reactions
- Referee rules: fouls, cards, advantage, free kicks, penalties, offside and stoppage time
- VAR-style review presentation and decision logic (not a real-world VAR service)
- Replay capture, slow motion and camera cuts
- Broadcast camera, tactical camera and player-follow camera
- Weather audio and stadium ambience

## 6. PC + Mobile design
### Windows PC
- Keyboard/mouse and controller support
- Graphics menu: resolution, fullscreen, VSync, quality presets, shadows, effects, textures
- High-quality assets and scalability tiers; profile GPU/CPU before setting targets.

### Android Mobile
- Touch HUD: virtual movement stick and pass/shoot/sprint/switch buttons
- Adjustable button layout, sensitivity and accessibility options
- Lower crowd density, simplified shadows/reflections, reduced particles and LODs
- Texture compression and memory budgets; device-specific quality presets
- Thermal and battery testing on real Android devices
- Package and test on a range of devices before claiming compatibility.

## 7. Recommended production order
Phase A: stable 11v11 match loop, pitch, goals, timer, score, restart, pause.
Phase B: ball control, pass/shoot, player switching, goalkeeper saves and collisions.
Phase C: rigged players, kits, locomotion and core football animation.
Phase D: tactical AI, stamina, referee rules and match events.
Phase E: stadium art, crowd, LED boards, lighting and weather.
Phase F: commentary, replay and broadcast presentation.
Phase G: PC controller/settings; Android touch UI, optimization and device QA.

## Important
A high-end PC visual target and a mobile target need different scalability profiles. Do not assume one maximum-quality scene will run well on every phone. Build the PC version first, then profile and optimize a mobile configuration. Use original or properly licensed assets.
