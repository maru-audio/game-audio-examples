using Maru.GameAudio.Modules;
using UnityEngine;

namespace Maru.GameAudio
{
    // Gameplay telemetry only; the module owns synthesis and control smoothing.
    [RequireComponent(typeof(EngineSynthSource))]
    public sealed class EngineSynthDriver : MonoBehaviour
    {
        public float rpm = 900;
        public float throttle;
        public int gear = 1;
        [Tooltip("Road speed in km/h.")]
        public float speed;
        EngineSynthSource audioModule;
        int modeId, rpmId, throttleId, gearId, speedId;
        bool bound;

        void OnEnable() { bound = false; }

        void Update()
        {
            if (audioModule == null) audioModule = GetComponent<EngineSynthSource>();
            if (!audioModule.Ready) return;
            if (!bound)
            {
                modeId = audioModule.ParameterIndex("drive.mode");
                rpmId = audioModule.ParameterIndex("car.rpm");
                throttleId = audioModule.ParameterIndex("car.throttle");
                gearId = audioModule.ParameterIndex("car.gear");
                speedId = audioModule.ParameterIndex("car.speed");
                bound = modeId >= 0 && rpmId >= 0 && throttleId >= 0 && gearId >= 0 && speedId >= 0;
                if (!bound)
                {
                    Debug.LogError("Engine Synth gameplay parameters are missing; re-export the module.", this);
                    enabled = false;
                    return;
                }
            }
            // Reapply Game mode after source reactivation or audio-device changes.
            bool accepted = audioModule.SetParameter(modeId, 0);
            accepted &= audioModule.SetParameter(rpmId, rpm);
            accepted &= audioModule.SetParameter(throttleId, throttle);
            accepted &= audioModule.SetParameter(gearId, gear);
            accepted &= audioModule.SetParameter(speedId, speed);
            if (!accepted)
            {
                Debug.LogError("Engine Synth rejected gameplay telemetry; check Modules/engine-synth.json ranges.", this);
                enabled = false;
            }
        }
    }
}
