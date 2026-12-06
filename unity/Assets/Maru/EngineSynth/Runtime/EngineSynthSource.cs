// Generated from the module declaration.
using UnityEngine;

namespace Maru.GameAudio.Modules
{
    [AddComponentMenu("Maru/Engine Synth")]
    public sealed class EngineSynthSource : MaruGameSource
    {
        public override MaruGameModule Module => EngineSynthModule.Instance;
        EngineSynthControls controls;
        /// <summary>Typed controls; see EngineSynthControls.cs.</summary>
        public EngineSynthControls Controls => controls ??= new EngineSynthControls(this);
    }
}
