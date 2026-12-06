// Generated from com.maruaudio.engine-synth module metadata by the Maru game handoff. Do not edit.
using UnityEngine;

namespace Maru.GameAudio.Modules
{
    /// <summary>Mode. Who drives: Game follows RPM, throttle, gear and speed sent from outside, Drive takes the pedals, Auto lap plays a repeatable lap. Options: Game | Drive | Auto lap. Default Drive. Path drive.mode.</summary>
    public enum EngineSynthDriveMode { Game = 0, Drive = 1, AutoLap = 2 }

    /// <summary>Layout. Inline, cross-plane V (the V8 burble), flat-plane V (a high scream) or boxer (an unequal-header rumble). Options: Inline | V cross-plane | V flat-plane | Boxer. Default V cross-plane. Path engine.layout.</summary>
    public enum EngineSynthEngineLayout { Inline = 0, VCrossPlane = 1, VFlatPlane = 2, Boxer = 3 }

    /// <summary>Induction. Natural aspiration, a turbo with lag, whistle and blow-off, or a whining supercharger. Options: Natural | Turbo | Supercharger. Default Turbo. Path engine.induction.</summary>
    public enum EngineSynthEngineInduction { Natural = 0, Turbo = 1, Supercharger = 2 }

    /// <summary>Listener. Where you listen from: behind the exhaust, the engine bay, the cabin or trackside as the car passes. Options: Exhaust | Engine bay | Cabin | Pass-by. Default Exhaust. Path listener.view.</summary>
    public enum EngineSynthListenerView { Exhaust = 0, EngineBay = 1, Cabin = 2, PassBy = 3 }

    /// <summary>Space. The surroundings: open air, a city street, a concrete garage or a tunnel, with their echoes and tail. Options: Open | Street | Garage | Tunnel. Default Garage. Path listener.space.</summary>
    public enum EngineSynthListenerSpace { Open = 0, Street = 1, Garage = 2, Tunnel = 3 }

    /// <summary>Gearbox. Automatic changes gear for you; Manual leaves gear changes to you. Options: Automatic | Manual. Default Automatic. Path drive.gearbox.</summary>
    public enum EngineSynthDriveGearbox { Automatic = 0, Manual = 1 }

    /// <summary>Detail. Full models the whole car. Far is a cheaper mono car for distant traffic: one exhaust bank, no cabin, valvetrain, whines or wind, and no echoes or reverb tail of its own. Options: Full | Far. Default Full. Path listener.detail.</summary>
    public enum EngineSynthListenerDetail { Full = 0, Far = 1 }

    /// <summary>Stable parameter paths for the string API and saved data.</summary>
    public static class EngineSynthPaths
    {
        public const string DriveMode = "drive.mode";
        public const string CarRpm = "car.rpm";
        public const string CarThrottle = "car.throttle";
        public const string CarGear = "car.gear";
        public const string EngineCylinders = "engine.cylinders";
        public const string EngineRough = "engine.rough";
        public const string EnginePipe = "engine.pipe";
        public const string EngineRedline = "engine.redline";
        public const string EngineCrackle = "engine.crackle";
        public const string ListenerDistance = "listener.distance";
        public const string MixExhaust = "mix.exhaust";
        public const string MixIntake = "mix.intake";
        public const string MixMechanical = "mix.mechanical";
        public const string MasterLevel = "master.level";
        public const string CarSpeed = "car.speed";
        public const string EngineLayout = "engine.layout";
        public const string EngineInduction = "engine.induction";
        public const string EngineMuffler = "engine.muffler";
        public const string EngineCold = "engine.cold";
        public const string ListenerView = "listener.view";
        public const string MixRoad = "mix.road";
        public const string ExhaustHeader = "exhaust.header";
        public const string ExhaustChamber = "exhaust.chamber";
        public const string ExhaustTail = "exhaust.tail";
        public const string ExhaustBore = "exhaust.bore";
        public const string ListenerSpace = "listener.space";
        public const string MixSpace = "mix.space";
        public const string CarBrake = "car.brake";
        public const string DriveGearbox = "drive.gearbox";
        public const string ListenerDetail = "listener.detail";
    }

    /// <summary>Typed controls for Engine Synth. Values are physical units;
    /// setters clamp to the declared range. Writes before the source is Ready are dropped.</summary>
    public sealed class EngineSynthControls
    {
        public const string ModuleId = "com.maruaudio.engine-synth";

        readonly MaruGameSource source;
        public EngineSynthControls(MaruGameSource source) { this.source = source; }
        public MaruGameSource Source => source;
        public bool Ready => source.Ready;

        /// <summary>Mode. Who drives: Game follows RPM, throttle, gear and speed sent from outside, Drive takes the pedals, Auto lap plays a repeatable lap. Options: Game | Drive | Auto lap. Default Drive. Path drive.mode.</summary>
        public EngineSynthDriveMode DriveMode
        {
            get => (EngineSynthDriveMode)(int)System.Math.Round(source.GetParameter(0));
            set => source.SetParameter(0, Mathf.Clamp((int)value, 0, 2));
        }

        /// <summary>RPM. Engine speed in revolutions per minute: the pitch and pulse rate of the firing; driven by the car model outside Game mode. Range 600-9000 rpm. Default 900 rpm. Path car.rpm.</summary>
        public float CarRpm
        {
            get => (float)source.GetParameter(1);
            set => source.SetParameter(1, Mathf.Clamp(value, 600f, 9000f));
        }

        /// <summary>Throttle. How far the accelerator is pressed: more load, louder and harsher; lifting off brings pops and engine braking. Range 0-1 fraction. Default 0. Path car.throttle.</summary>
        public float CarThrottle
        {
            get => (float)source.GetParameter(2);
            set => source.SetParameter(2, Mathf.Clamp(value, 0f, 1f));
        }

        /// <summary>Gear. The selected gear, 0 for neutral; sets how road speed and engine speed relate. Range 0-6. Default 1. Path car.gear.</summary>
        public int CarGear
        {
            get => (int)System.Math.Round(source.GetParameter(3));
            set => source.SetParameter(3, Mathf.Clamp(value, 0, 6));
        }

        /// <summary>Cylinders. How many cylinders fire per cycle, which sets the pulse rate and the character of the burble. Range 2-8. Default 4. Path engine.cylinders.</summary>
        public int EngineCylinders
        {
            get => (int)System.Math.Round(source.GetParameter(4));
            set => source.SetParameter(4, Mathf.Clamp(value, 2, 8));
        }

        /// <summary>Roughness. Uneven firing and cylinder-to-cylinder variation, from smooth to lumpy. Range 0-1 fraction. Default 0.37. Path engine.rough.</summary>
        public float EngineRough
        {
            get => (float)source.GetParameter(5);
            set => source.SetParameter(5, Mathf.Clamp(value, 0f, 1f));
        }

        /// <summary>Exhaust pipe. The mid-pipe length, from short to long, which moves where the exhaust resonances fall. Range 0-1 fraction. Default 0.89. Path engine.pipe.</summary>
        public float EnginePipe
        {
            get => (float)source.GetParameter(6);
            set => source.SetParameter(6, Mathf.Clamp(value, 0f, 1f));
        }

        /// <summary>Redline. Where the automatic gearbox shifts and the engine stops revving higher. Range 4500-9000 rpm. Default 8200 rpm. Path engine.redline.</summary>
        public float EngineRedline
        {
            get => (float)source.GetParameter(7);
            set => source.SetParameter(7, Mathf.Clamp(value, 4500f, 9000f));
        }

        /// <summary>Crackle. How often unburnt fuel pops in the exhaust when you lift off the throttle (afterfire). Range 0-1 fraction. Default 0.4. Path engine.crackle.</summary>
        public float EngineCrackle
        {
            get => (float)source.GetParameter(8);
            set => source.SetParameter(8, Mathf.Clamp(value, 0f, 1f));
        }

        /// <summary>Distance. How far away you hear the car: quieter and darker further away. Range 0-1 fraction. Default 0.44. Path listener.distance.</summary>
        public float ListenerDistance
        {
            get => (float)source.GetParameter(9);
            set => source.SetParameter(9, Mathf.Clamp(value, 0f, 1f));
        }

        /// <summary>Exhaust. Level of the exhaust in the mix. Range 0-1 fraction. Default 1. Path mix.exhaust.</summary>
        public float MixExhaust
        {
            get => (float)source.GetParameter(10);
            set => source.SetParameter(10, Mathf.Clamp(value, 0f, 1f));
        }

        /// <summary>Intake. Level of the intake roar and induction sounds in the mix. Range 0-1 fraction. Default 0.45. Path mix.intake.</summary>
        public float MixIntake
        {
            get => (float)source.GetParameter(11);
            set => source.SetParameter(11, Mathf.Clamp(value, 0f, 1f));
        }

        /// <summary>Mechanical. Level of the valvetrain, block and gearbox noise in the mix. Range 0-1 fraction. Default 0.62. Path mix.mechanical.</summary>
        public float MixMechanical
        {
            get => (float)source.GetParameter(12);
            set => source.SetParameter(12, Mathf.Clamp(value, 0f, 1f));
        }

        /// <summary>Level. The overall output level. Range 0-1 fraction. Default 0.7. Path master.level.</summary>
        public float MasterLevel
        {
            get => (float)source.GetParameter(13);
            set => source.SetParameter(13, Mathf.Clamp(value, 0f, 1f));
        }

        /// <summary>Speed. Road speed in km/h, which drives tyre and wind noise and the pass-by Doppler shift. Range 0-300 km/h. Default 0 km/h. Path car.speed.</summary>
        public float CarSpeed
        {
            get => (float)source.GetParameter(14);
            set => source.SetParameter(14, Mathf.Clamp(value, 0f, 300f));
        }

        /// <summary>Layout. Inline, cross-plane V (the V8 burble), flat-plane V (a high scream) or boxer (an unequal-header rumble). Options: Inline | V cross-plane | V flat-plane | Boxer. Default V cross-plane. Path engine.layout.</summary>
        public EngineSynthEngineLayout EngineLayout
        {
            get => (EngineSynthEngineLayout)(int)System.Math.Round(source.GetParameter(15));
            set => source.SetParameter(15, Mathf.Clamp((int)value, 0, 3));
        }

        /// <summary>Induction. Natural aspiration, a turbo with lag, whistle and blow-off, or a whining supercharger. Options: Natural | Turbo | Supercharger. Default Turbo. Path engine.induction.</summary>
        public EngineSynthEngineInduction EngineInduction
        {
            get => (EngineSynthEngineInduction)(int)System.Math.Round(source.GetParameter(16));
            set => source.SetParameter(16, Mathf.Clamp((int)value, 0, 2));
        }

        /// <summary>Muffler. From a straight, loud pipe to a quiet stock muffler. Range 0-1 fraction. Default 0.91. Path engine.muffler.</summary>
        public float EngineMuffler
        {
            get => (float)source.GetParameter(17);
            set => source.SetParameter(17, Mathf.Clamp(value, 0f, 1f));
        }

        /// <summary>Cold start. A cold start: the starter cranks and the engine catches to a fast, lumpy idle. Range 0-1 fraction. Default 0. Path engine.cold.</summary>
        public float EngineCold
        {
            get => (float)source.GetParameter(18);
            set => source.SetParameter(18, Mathf.Clamp(value, 0f, 1f));
        }

        /// <summary>Listener. Where you listen from: behind the exhaust, the engine bay, the cabin or trackside as the car passes. Options: Exhaust | Engine bay | Cabin | Pass-by. Default Exhaust. Path listener.view.</summary>
        public EngineSynthListenerView ListenerView
        {
            get => (EngineSynthListenerView)(int)System.Math.Round(source.GetParameter(19));
            set => source.SetParameter(19, Mathf.Clamp((int)value, 0, 3));
        }

        /// <summary>Road and wind. Level of the tyre and wind noise in the mix. Range 0-1 fraction. Default 0. Path mix.road.</summary>
        public float MixRoad
        {
            get => (float)source.GetParameter(20);
            set => source.SetParameter(20, Mathf.Clamp(value, 0f, 1f));
        }

        /// <summary>Headers. Length of the header pipes from each cylinder to the collector, which sets the lowest exhaust resonances. Range 0.3-1.2 m. Default 0.66 m. Path exhaust.header.</summary>
        public float ExhaustHeader
        {
            get => (float)source.GetParameter(21);
            set => source.SetParameter(21, Mathf.Clamp(value, 0.3f, 1.2f));
        }

        /// <summary>Muffler length. Length of the muffler body, which moves the resonances it adds and absorbs. Range 0.2-0.9 m. Default 0.9 m. Path exhaust.chamber.</summary>
        public float ExhaustChamber
        {
            get => (float)source.GetParameter(22);
            set => source.SetParameter(22, Mathf.Clamp(value, 0.2f, 0.9f));
        }

        /// <summary>Tailpipe. Length of the tailpipe after the muffler, which sets the last resonance before the sound radiates. Range 0.15-1.5 m. Default 1.5 m. Path exhaust.tail.</summary>
        public float ExhaustTail
        {
            get => (float)source.GetParameter(23);
            set => source.SetParameter(23, Mathf.Clamp(value, 0.15f, 1.5f));
        }

        /// <summary>Pipe bore. The pipe's diameter: a wide bore radiates lower and loses less to the walls; a narrow one sounds tighter and more damped. Range 35-90 mm. Default 90 mm. Path exhaust.bore.</summary>
        public float ExhaustBore
        {
            get => (float)source.GetParameter(24);
            set => source.SetParameter(24, Mathf.Clamp(value, 35f, 90f));
        }

        /// <summary>Space. The surroundings: open air, a city street, a concrete garage or a tunnel, with their echoes and tail. Options: Open | Street | Garage | Tunnel. Default Garage. Path listener.space.</summary>
        public EngineSynthListenerSpace ListenerSpace
        {
            get => (EngineSynthListenerSpace)(int)System.Math.Round(source.GetParameter(25));
            set => source.SetParameter(25, Mathf.Clamp((int)value, 0, 3));
        }

        /// <summary>Space amount. How much of the echoes and reverb of the chosen space you hear. Range 0-1 fraction. Default 0.5. Path mix.space.</summary>
        public float MixSpace
        {
            get => (float)source.GetParameter(26);
            set => source.SetParameter(26, Mathf.Clamp(value, 0f, 1f));
        }

        /// <summary>Brake. How hard the brake is pressed in Drive mode, slowing the car and dropping the revs. Range 0-1 fraction. Default 0. Path car.brake.</summary>
        public float CarBrake
        {
            get => (float)source.GetParameter(27);
            set => source.SetParameter(27, Mathf.Clamp(value, 0f, 1f));
        }

        /// <summary>Gearbox. Automatic changes gear for you; Manual leaves gear changes to you. Options: Automatic | Manual. Default Automatic. Path drive.gearbox.</summary>
        public EngineSynthDriveGearbox DriveGearbox
        {
            get => (EngineSynthDriveGearbox)(int)System.Math.Round(source.GetParameter(28));
            set => source.SetParameter(28, Mathf.Clamp((int)value, 0, 1));
        }

        /// <summary>Detail. Full models the whole car. Far is a cheaper mono car for distant traffic: one exhaust bank, no cabin, valvetrain, whines or wind, and no echoes or reverb tail of its own. Options: Full | Far. Default Full. Path listener.detail.</summary>
        public EngineSynthListenerDetail ListenerDetail
        {
            get => (EngineSynthListenerDetail)(int)System.Math.Round(source.GetParameter(29));
            set => source.SetParameter(29, Mathf.Clamp((int)value, 0, 1));
        }
    }
}
