using UnityEngine;

namespace Maru.GameAudio
{
    // Audition gestures only. Drive mode in the Processor owns RPM and shifting.
    public sealed class EngineSynthPedalCycle
    {
        uint random;
        int stage = -1;
        float elapsed, duration, fromGas, fromBrake, toGas, toBrake;
        public float Gas { get; private set; }
        public float Brake { get; private set; }
        public float Progress => duration > 0 ? Mathf.Clamp01(elapsed / duration) : 0;
        public string Phase { get; private set; } = "Ready";
        public void Reset(uint seed = 4817)
        {
            random = seed == 0 ? 1u : seed;
            stage = -1; elapsed = duration = Gas = Brake = 0;
        }
        float Random01()
        {
            random ^= random << 13; random ^= random >> 17; random ^= random << 5;
            return (random & 0xffffff) / 16777216f;
        }
        public void Step(float seconds, float length, float variation)
        {
            if (seconds <= 0) return;
            if (stage < 0 || elapsed >= duration)
            {
                stage = (stage + 1) % 6;
                fromGas = Gas; fromBrake = Brake;
                float jitter = Mathf.Lerp(1, 0.75f + Random01() * 0.5f, Mathf.Clamp01(variation));
                duration = Mathf.Max(0.4f, length / 6 * jitter);
                elapsed = 0;
                float pressure = Mathf.Lerp(1, 0.65f + Random01() * 0.35f, Mathf.Clamp01(variation));
                toBrake = 0;
                switch (stage)
                {
                    case 0: Phase = "Gentle pull"; toGas = 0.38f * pressure; break;
                    case 1: Phase = "Accelerate"; toGas = 0.95f * pressure; break;
                    case 2: Phase = "Hold the pedal"; toGas = 0.78f * pressure; break;
                    case 3: Phase = "Lift and coast"; toGas = 0; break;
                    case 4: Phase = "Brake"; toGas = 0; toBrake = 0.8f * pressure; break;
                    default: Phase = "Release"; toGas = 0; break;
                }
            }
            elapsed += seconds;
            float curve = Mathf.SmoothStep(0, 1, Mathf.Clamp01(elapsed / (duration * 0.72f)));
            Gas = Mathf.Clamp01(Mathf.Lerp(fromGas, toGas, curve));
            Brake = Mathf.Clamp01(Mathf.Lerp(fromBrake, toBrake, curve));
        }
    }
}
