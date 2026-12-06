// Generated from com.maruaudio.engine-synth module metadata by the Maru game handoff. Do not edit.

/** Takes physical parameter values by path, e.g. a `@maruaudio/module-player` controller. */
export interface MaruParameterTarget {
  setParam(path: string, value: number): unknown
}

export const ENGINE_SYNTH_MODULE_ID = "com.maruaudio.engine-synth"

/** Stable parameter paths by wrapper property name. */
export const ENGINE_SYNTH_PATHS = {
  driveMode: "drive.mode",
  carRpm: "car.rpm",
  carThrottle: "car.throttle",
  carGear: "car.gear",
  engineCylinders: "engine.cylinders",
  engineRough: "engine.rough",
  enginePipe: "engine.pipe",
  engineRedline: "engine.redline",
  engineCrackle: "engine.crackle",
  listenerDistance: "listener.distance",
  mixExhaust: "mix.exhaust",
  mixIntake: "mix.intake",
  mixMechanical: "mix.mechanical",
  masterLevel: "master.level",
  carSpeed: "car.speed",
  engineLayout: "engine.layout",
  engineInduction: "engine.induction",
  engineMuffler: "engine.muffler",
  engineCold: "engine.cold",
  listenerView: "listener.view",
  mixRoad: "mix.road",
  exhaustHeader: "exhaust.header",
  exhaustChamber: "exhaust.chamber",
  exhaustTail: "exhaust.tail",
  exhaustBore: "exhaust.bore",
  listenerSpace: "listener.space",
  mixSpace: "mix.space",
  carBrake: "car.brake",
  driveGearbox: "drive.gearbox",
  listenerDetail: "listener.detail",
} as const

/** Mode. Who drives: Game follows RPM, throttle, gear and speed sent from outside, Drive takes the pedals, Auto lap plays a repeatable lap. Options: Game | Drive | Auto lap. Default Drive. Path drive.mode. */
export const EngineSynthDriveMode = { Game: 0, Drive: 1, AutoLap: 2 } as const
export type EngineSynthDriveMode = (typeof EngineSynthDriveMode)[keyof typeof EngineSynthDriveMode]

/** Layout. Inline, cross-plane V (the V8 burble), flat-plane V (a high scream) or boxer (an unequal-header rumble). Options: Inline | V cross-plane | V flat-plane | Boxer. Default V cross-plane. Path engine.layout. */
export const EngineSynthEngineLayout = { Inline: 0, VCrossPlane: 1, VFlatPlane: 2, Boxer: 3 } as const
export type EngineSynthEngineLayout = (typeof EngineSynthEngineLayout)[keyof typeof EngineSynthEngineLayout]

/** Induction. Natural aspiration, a turbo with lag, whistle and blow-off, or a whining supercharger. Options: Natural | Turbo | Supercharger. Default Turbo. Path engine.induction. */
export const EngineSynthEngineInduction = { Natural: 0, Turbo: 1, Supercharger: 2 } as const
export type EngineSynthEngineInduction = (typeof EngineSynthEngineInduction)[keyof typeof EngineSynthEngineInduction]

/** Listener. Where you listen from: behind the exhaust, the engine bay, the cabin or trackside as the car passes. Options: Exhaust | Engine bay | Cabin | Pass-by. Default Exhaust. Path listener.view. */
export const EngineSynthListenerView = { Exhaust: 0, EngineBay: 1, Cabin: 2, PassBy: 3 } as const
export type EngineSynthListenerView = (typeof EngineSynthListenerView)[keyof typeof EngineSynthListenerView]

/** Space. The surroundings: open air, a city street, a concrete garage or a tunnel, with their echoes and tail. Options: Open | Street | Garage | Tunnel. Default Garage. Path listener.space. */
export const EngineSynthListenerSpace = { Open: 0, Street: 1, Garage: 2, Tunnel: 3 } as const
export type EngineSynthListenerSpace = (typeof EngineSynthListenerSpace)[keyof typeof EngineSynthListenerSpace]

/** Gearbox. Automatic changes gear for you; Manual leaves gear changes to you. Options: Automatic | Manual. Default Automatic. Path drive.gearbox. */
export const EngineSynthDriveGearbox = { Automatic: 0, Manual: 1 } as const
export type EngineSynthDriveGearbox = (typeof EngineSynthDriveGearbox)[keyof typeof EngineSynthDriveGearbox]

/** Detail. Full models the whole car. Far is a cheaper mono car for distant traffic: one exhaust bank, no cabin, valvetrain, whines or wind, and no echoes or reverb tail of its own. Options: Full | Far. Default Full. Path listener.detail. */
export const EngineSynthListenerDetail = { Full: 0, Far: 1 } as const
export type EngineSynthListenerDetail = (typeof EngineSynthListenerDetail)[keyof typeof EngineSynthListenerDetail]

const clamp = (value: number, min: number, max: number) => Math.min(max, Math.max(min, value))

/** Typed controls for Engine Synth. Values are physical units; setters clamp. */
export class EngineSynthControls {
  readonly #target: MaruParameterTarget
  readonly #values: Record<string, number> = {
    "drive.mode": 1,
    "car.rpm": 900,
    "car.throttle": 0,
    "car.gear": 1,
    "engine.cylinders": 4,
    "engine.rough": 0.37,
    "engine.pipe": 0.89,
    "engine.redline": 8200,
    "engine.crackle": 0.4,
    "listener.distance": 0.44,
    "mix.exhaust": 1,
    "mix.intake": 0.45,
    "mix.mechanical": 0.62,
    "master.level": 0.7,
    "car.speed": 0,
    "engine.layout": 1,
    "engine.induction": 1,
    "engine.muffler": 0.91,
    "engine.cold": 0,
    "listener.view": 0,
    "mix.road": 0,
    "exhaust.header": 0.66,
    "exhaust.chamber": 0.9,
    "exhaust.tail": 1.5,
    "exhaust.bore": 90,
    "listener.space": 2,
    "mix.space": 0.5,
    "car.brake": 0,
    "drive.gearbox": 0,
    "listener.detail": 0,
  }

  constructor(target: MaruParameterTarget) {
    this.#target = target
  }

  #write(path: string, value: number) {
    if (!Number.isFinite(value)) throw new Error(`${path} needs a finite value`)
    this.#values[path] = value
    this.#target.setParam(path, value)
  }

  /** Mode. Who drives: Game follows RPM, throttle, gear and speed sent from outside, Drive takes the pedals, Auto lap plays a repeatable lap. Options: Game | Drive | Auto lap. Default Drive. Path drive.mode. */
  get driveMode(): EngineSynthDriveMode {
    return this.#values["drive.mode"] as EngineSynthDriveMode
  }
  set driveMode(value: EngineSynthDriveMode) {
    this.#write("drive.mode", clamp(Math.round(value), 0, 2))
  }

  /** RPM. Engine speed in revolutions per minute: the pitch and pulse rate of the firing; driven by the car model outside Game mode. Range 600-9000 rpm. Default 900 rpm. Path car.rpm. */
  get carRpm(): number {
    return this.#values["car.rpm"]!
  }
  set carRpm(value: number) {
    this.#write("car.rpm", clamp(value, 600, 9000))
  }

  /** Throttle. How far the accelerator is pressed: more load, louder and harsher; lifting off brings pops and engine braking. Range 0-1 fraction. Default 0. Path car.throttle. */
  get carThrottle(): number {
    return this.#values["car.throttle"]!
  }
  set carThrottle(value: number) {
    this.#write("car.throttle", clamp(value, 0, 1))
  }

  /** Gear. The selected gear, 0 for neutral; sets how road speed and engine speed relate. Range 0-6. Default 1. Path car.gear. */
  get carGear(): number {
    return this.#values["car.gear"]!
  }
  set carGear(value: number) {
    this.#write("car.gear", clamp(Math.round(value), 0, 6))
  }

  /** Cylinders. How many cylinders fire per cycle, which sets the pulse rate and the character of the burble. Range 2-8. Default 4. Path engine.cylinders. */
  get engineCylinders(): number {
    return this.#values["engine.cylinders"]!
  }
  set engineCylinders(value: number) {
    this.#write("engine.cylinders", clamp(Math.round(value), 2, 8))
  }

  /** Roughness. Uneven firing and cylinder-to-cylinder variation, from smooth to lumpy. Range 0-1 fraction. Default 0.37. Path engine.rough. */
  get engineRough(): number {
    return this.#values["engine.rough"]!
  }
  set engineRough(value: number) {
    this.#write("engine.rough", clamp(value, 0, 1))
  }

  /** Exhaust pipe. The mid-pipe length, from short to long, which moves where the exhaust resonances fall. Range 0-1 fraction. Default 0.89. Path engine.pipe. */
  get enginePipe(): number {
    return this.#values["engine.pipe"]!
  }
  set enginePipe(value: number) {
    this.#write("engine.pipe", clamp(value, 0, 1))
  }

  /** Redline. Where the automatic gearbox shifts and the engine stops revving higher. Range 4500-9000 rpm. Default 8200 rpm. Path engine.redline. */
  get engineRedline(): number {
    return this.#values["engine.redline"]!
  }
  set engineRedline(value: number) {
    this.#write("engine.redline", clamp(value, 4500, 9000))
  }

  /** Crackle. How often unburnt fuel pops in the exhaust when you lift off the throttle (afterfire). Range 0-1 fraction. Default 0.4. Path engine.crackle. */
  get engineCrackle(): number {
    return this.#values["engine.crackle"]!
  }
  set engineCrackle(value: number) {
    this.#write("engine.crackle", clamp(value, 0, 1))
  }

  /** Distance. How far away you hear the car: quieter and darker further away. Range 0-1 fraction. Default 0.44. Path listener.distance. */
  get listenerDistance(): number {
    return this.#values["listener.distance"]!
  }
  set listenerDistance(value: number) {
    this.#write("listener.distance", clamp(value, 0, 1))
  }

  /** Exhaust. Level of the exhaust in the mix. Range 0-1 fraction. Default 1. Path mix.exhaust. */
  get mixExhaust(): number {
    return this.#values["mix.exhaust"]!
  }
  set mixExhaust(value: number) {
    this.#write("mix.exhaust", clamp(value, 0, 1))
  }

  /** Intake. Level of the intake roar and induction sounds in the mix. Range 0-1 fraction. Default 0.45. Path mix.intake. */
  get mixIntake(): number {
    return this.#values["mix.intake"]!
  }
  set mixIntake(value: number) {
    this.#write("mix.intake", clamp(value, 0, 1))
  }

  /** Mechanical. Level of the valvetrain, block and gearbox noise in the mix. Range 0-1 fraction. Default 0.62. Path mix.mechanical. */
  get mixMechanical(): number {
    return this.#values["mix.mechanical"]!
  }
  set mixMechanical(value: number) {
    this.#write("mix.mechanical", clamp(value, 0, 1))
  }

  /** Level. The overall output level. Range 0-1 fraction. Default 0.7. Path master.level. */
  get masterLevel(): number {
    return this.#values["master.level"]!
  }
  set masterLevel(value: number) {
    this.#write("master.level", clamp(value, 0, 1))
  }

  /** Speed. Road speed in km/h, which drives tyre and wind noise and the pass-by Doppler shift. Range 0-300 km/h. Default 0 km/h. Path car.speed. */
  get carSpeed(): number {
    return this.#values["car.speed"]!
  }
  set carSpeed(value: number) {
    this.#write("car.speed", clamp(value, 0, 300))
  }

  /** Layout. Inline, cross-plane V (the V8 burble), flat-plane V (a high scream) or boxer (an unequal-header rumble). Options: Inline | V cross-plane | V flat-plane | Boxer. Default V cross-plane. Path engine.layout. */
  get engineLayout(): EngineSynthEngineLayout {
    return this.#values["engine.layout"] as EngineSynthEngineLayout
  }
  set engineLayout(value: EngineSynthEngineLayout) {
    this.#write("engine.layout", clamp(Math.round(value), 0, 3))
  }

  /** Induction. Natural aspiration, a turbo with lag, whistle and blow-off, or a whining supercharger. Options: Natural | Turbo | Supercharger. Default Turbo. Path engine.induction. */
  get engineInduction(): EngineSynthEngineInduction {
    return this.#values["engine.induction"] as EngineSynthEngineInduction
  }
  set engineInduction(value: EngineSynthEngineInduction) {
    this.#write("engine.induction", clamp(Math.round(value), 0, 2))
  }

  /** Muffler. From a straight, loud pipe to a quiet stock muffler. Range 0-1 fraction. Default 0.91. Path engine.muffler. */
  get engineMuffler(): number {
    return this.#values["engine.muffler"]!
  }
  set engineMuffler(value: number) {
    this.#write("engine.muffler", clamp(value, 0, 1))
  }

  /** Cold start. A cold start: the starter cranks and the engine catches to a fast, lumpy idle. Range 0-1 fraction. Default 0. Path engine.cold. */
  get engineCold(): number {
    return this.#values["engine.cold"]!
  }
  set engineCold(value: number) {
    this.#write("engine.cold", clamp(value, 0, 1))
  }

  /** Listener. Where you listen from: behind the exhaust, the engine bay, the cabin or trackside as the car passes. Options: Exhaust | Engine bay | Cabin | Pass-by. Default Exhaust. Path listener.view. */
  get listenerView(): EngineSynthListenerView {
    return this.#values["listener.view"] as EngineSynthListenerView
  }
  set listenerView(value: EngineSynthListenerView) {
    this.#write("listener.view", clamp(Math.round(value), 0, 3))
  }

  /** Road and wind. Level of the tyre and wind noise in the mix. Range 0-1 fraction. Default 0. Path mix.road. */
  get mixRoad(): number {
    return this.#values["mix.road"]!
  }
  set mixRoad(value: number) {
    this.#write("mix.road", clamp(value, 0, 1))
  }

  /** Headers. Length of the header pipes from each cylinder to the collector, which sets the lowest exhaust resonances. Range 0.3-1.2 m. Default 0.66 m. Path exhaust.header. */
  get exhaustHeader(): number {
    return this.#values["exhaust.header"]!
  }
  set exhaustHeader(value: number) {
    this.#write("exhaust.header", clamp(value, 0.3, 1.2))
  }

  /** Muffler length. Length of the muffler body, which moves the resonances it adds and absorbs. Range 0.2-0.9 m. Default 0.9 m. Path exhaust.chamber. */
  get exhaustChamber(): number {
    return this.#values["exhaust.chamber"]!
  }
  set exhaustChamber(value: number) {
    this.#write("exhaust.chamber", clamp(value, 0.2, 0.9))
  }

  /** Tailpipe. Length of the tailpipe after the muffler, which sets the last resonance before the sound radiates. Range 0.15-1.5 m. Default 1.5 m. Path exhaust.tail. */
  get exhaustTail(): number {
    return this.#values["exhaust.tail"]!
  }
  set exhaustTail(value: number) {
    this.#write("exhaust.tail", clamp(value, 0.15, 1.5))
  }

  /** Pipe bore. The pipe's diameter: a wide bore radiates lower and loses less to the walls; a narrow one sounds tighter and more damped. Range 35-90 mm. Default 90 mm. Path exhaust.bore. */
  get exhaustBore(): number {
    return this.#values["exhaust.bore"]!
  }
  set exhaustBore(value: number) {
    this.#write("exhaust.bore", clamp(value, 35, 90))
  }

  /** Space. The surroundings: open air, a city street, a concrete garage or a tunnel, with their echoes and tail. Options: Open | Street | Garage | Tunnel. Default Garage. Path listener.space. */
  get listenerSpace(): EngineSynthListenerSpace {
    return this.#values["listener.space"] as EngineSynthListenerSpace
  }
  set listenerSpace(value: EngineSynthListenerSpace) {
    this.#write("listener.space", clamp(Math.round(value), 0, 3))
  }

  /** Space amount. How much of the echoes and reverb of the chosen space you hear. Range 0-1 fraction. Default 0.5. Path mix.space. */
  get mixSpace(): number {
    return this.#values["mix.space"]!
  }
  set mixSpace(value: number) {
    this.#write("mix.space", clamp(value, 0, 1))
  }

  /** Brake. How hard the brake is pressed in Drive mode, slowing the car and dropping the revs. Range 0-1 fraction. Default 0. Path car.brake. */
  get carBrake(): number {
    return this.#values["car.brake"]!
  }
  set carBrake(value: number) {
    this.#write("car.brake", clamp(value, 0, 1))
  }

  /** Gearbox. Automatic changes gear for you; Manual leaves gear changes to you. Options: Automatic | Manual. Default Automatic. Path drive.gearbox. */
  get driveGearbox(): EngineSynthDriveGearbox {
    return this.#values["drive.gearbox"] as EngineSynthDriveGearbox
  }
  set driveGearbox(value: EngineSynthDriveGearbox) {
    this.#write("drive.gearbox", clamp(Math.round(value), 0, 1))
  }

  /** Detail. Full models the whole car. Far is a cheaper mono car for distant traffic: one exhaust bank, no cabin, valvetrain, whines or wind, and no echoes or reverb tail of its own. Options: Full | Far. Default Full. Path listener.detail. */
  get listenerDetail(): EngineSynthListenerDetail {
    return this.#values["listener.detail"] as EngineSynthListenerDetail
  }
  set listenerDetail(value: EngineSynthListenerDetail) {
    this.#write("listener.detail", clamp(Math.round(value), 0, 1))
  }
}
