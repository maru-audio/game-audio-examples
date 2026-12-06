using Maru.GameAudio;
using UnityEditor;
using UnityEngine;

[CustomEditor(typeof(MaruGameSource), true)]
public sealed class MaruGameSourceInspector : Editor
{
    public override bool RequiresConstantRepaint() => Application.isPlaying;
    public override void OnInspectorGUI()
    {
        serializedObject.Update();
        var component = (MaruGameSource)target;
        var module = component.Module;
        var values = serializedObject.FindProperty("initialParameters");
        EditorGUILayout.LabelField(module.Id, EditorStyles.boldLabel);
        EditorGUILayout.LabelField("Native library", module.Library);
        EditorGUILayout.PropertyField(serializedObject.FindProperty("recordTimings"));
        if (Application.isPlaying)
            EditorGUILayout.LabelField(component.Ready
                ? $"Frame {component.Frame} · Late events {component.LateEvents} · Failed callbacks {component.ProcessFailures}"
                : "Native audio inactive");
        string group = null;
        foreach (var p in module.Parameters)
        {
            if (p.group != group)
            {
                EditorGUILayout.Space();
                EditorGUILayout.LabelField(p.group, EditorStyles.boldLabel);
                group = p.group;
            }
            SerializedProperty stored = null;
            for (int i = 0; i < values.arraySize; ++i)
            {
                var entry = values.GetArrayElementAtIndex(i);
                if (entry.FindPropertyRelative("path").stringValue == p.path) { stored = entry; break; }
            }
            float value = stored != null ? stored.FindPropertyRelative("value").floatValue : p.initial;
            if (component.Ready) value = (float)component.GetParameter(p.index);
            EditorGUI.BeginChangeCheck();
            var label = new GUIContent(p.label, p.path);
            if (p.type == "bool") value = EditorGUILayout.Toggle(label, value >= 0.5f) ? 1 : 0;
            else if (p.type == "enum") value = EditorGUILayout.Popup(p.label, Mathf.RoundToInt(value), p.options);
            else if (p.type == "int") value = EditorGUILayout.IntField(label, Mathf.RoundToInt(value));
            else value = EditorGUILayout.FloatField(label, value);
            if (!EditorGUI.EndChangeCheck() || float.IsNaN(value) || float.IsInfinity(value)) continue;
            value = Mathf.Clamp(value, p.min, p.max);
            if (component.Ready && !component.SetParameter(p.index, value)) continue;
            if (stored == null)
            {
                values.InsertArrayElementAtIndex(values.arraySize);
                stored = values.GetArrayElementAtIndex(values.arraySize - 1);
                stored.FindPropertyRelative("path").stringValue = p.path;
            }
            stored.FindPropertyRelative("value").floatValue = value;
        }
        serializedObject.ApplyModifiedProperties();
    }
}
