# Our Last Sync - Source Code
A 2-player online co-op game built in Unreal Engine 5.5, currently in development. Players control robots escaping a failing space station headed toward a black hole, using paired black hole and white hole abilities to solve puzzles together.

This repo is a snapshot of the C++ source code, updated periodically as the game progresses. The full Unreal project is managed separately in Plastic SCM and isn't included here.

## Systems
- **Space Anomalies** = black hole (pulls physics objects, stores what it consumes) and white hole (retrieves stored actors and ejects them), implemented as a single actor switched by type at runtime.
- **Multiplayer** - a custom `GameInstanceSubsystem` handling session creation, invitation and joining using Steam. Related to the LAN/Steam version built for [Finding Keys](https://github.com/yakshG/finding-keys-ue5) and the standalone [ue5.5-multiplayer-subsystem](https://github.com/yakshG/ue5.5-multiplayer-subsystem).
- **Player** - base robot character with Enhanced Input, line-trace-based ability targeting, and an interface-driven pickup/drop system.

## Status
In active development. Some systems are incomplete or subject to change.