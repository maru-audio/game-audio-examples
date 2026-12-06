import { createModulePlayer } from "@maruaudio/module-player"
import { EngineSynthControls, EngineSynthDriveMode } from "./engine-synth"

// definition: the module declaration; releaseUrl: its published browser Release.
const player = createModulePlayer({ definition, releaseUrl })
await player.start() // after a user gesture
const sound = new EngineSynthControls(player)
sound.driveMode = EngineSynthDriveMode.Game

function frame() {
  sound.carRpm = game.rpm // 600–9000 rpm
  sound.carThrottle = game.throttle // 0–1 fraction
  requestAnimationFrame(frame)
}
requestAnimationFrame(frame)
