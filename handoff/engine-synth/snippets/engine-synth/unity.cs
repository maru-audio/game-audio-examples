using Maru.GameAudio.Modules;
using UnityEngine;

public class EngineSynthAudio : MonoBehaviour
{
    public float rpm = 900f; // 600–9000 rpm
    public float throttle = 0f; // 0–1 fraction
    EngineSynthSource sound;

    void Start()
    {
        sound = gameObject.AddComponent<EngineSynthSource>(); // adds its AudioSource
        sound.Controls.DriveMode = EngineSynthDriveMode.Game;
    }

    void Update()
    {
        sound.Controls.CarRpm = rpm;
        sound.Controls.CarThrottle = throttle;
    }
}
