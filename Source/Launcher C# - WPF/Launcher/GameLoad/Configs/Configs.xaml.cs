using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Windows;
using System.Windows.Input;
using System.Windows.Interop;
using System.Windows.Threading;
using Microsoft.Win32;

namespace GameLoad.Configs
{
    public partial class Configs : Window
    {
        private const string OptionsSection = "[AntiLagOptions]";

        private readonly string configPath = System.IO.Path.Combine(
            AppDomain.CurrentDomain.BaseDirectory,
            "Data", "Custom", "config.ini"
        );
        private List<string> fileLines = new List<string>();
        private bool settingsReadFailed;
        private bool fpsWriteFailed;

        private const uint MonitorDefaultToNearest = 2;

        [StructLayout(LayoutKind.Sequential)]
        private struct MonitorRect
        {
            public int Left;
            public int Top;
            public int Right;
            public int Bottom;
        }

        [StructLayout(LayoutKind.Sequential)]
        private struct MonitorInfo
        {
            public int Size;
            public MonitorRect Bounds;
            public MonitorRect WorkArea;
            public uint Flags;
        }

        [DllImport("user32.dll")]
        private static extern IntPtr MonitorFromWindow(IntPtr hwnd, uint flags);

        [DllImport("user32.dll", CharSet = CharSet.Unicode)]
        [return: MarshalAs(UnmanagedType.Bool)]
        private static extern bool GetMonitorInfo(IntPtr monitor, ref MonitorInfo info);

        private void SaveFpsInstantly()
        {
            try
            {
                if (!File.Exists(configPath))
                    return;
                fileLines = File.ReadAllLines(configPath).ToList();
                int fpsReal = (int)sldFpsLimit.Value;
                if (fpsReal > 120) fpsReal = 120;
                SetValue("FpsLimit", fpsReal.ToString());
                File.WriteAllLines(configPath, fileLines);
            }
            catch (Exception)
            {
                if (fpsWriteFailed)
                    return;

                fpsWriteFailed = true;
                if (IsLoaded)
                {
                    Dispatcher.BeginInvoke(DispatcherPriority.Background, new Action(() =>
                    {
                        if (IsVisible)
                            ShowConfigWriteNotice();
                    }));
                }
            }
        }

        public Configs()
        {
            InitializeComponent();
            sldFpsLimit.ValueChanged += (s, e) =>
            {
                txtFpsValue.Text = $"{sldFpsLimit.Value:0} FPS";
                SaveFpsInstantly();
            };
            cmbResolution.SelectedIndex = 8;
            LoadConfig();
        }

        protected override void OnSourceInitialized(EventArgs e)
        {
            base.OnSourceInitialized(e);

            var handle = new WindowInteropHelper(this).Handle;
            var ownerHandle = Owner == null ? handle : new WindowInteropHelper(Owner).Handle;
            var monitor = MonitorFromWindow(ownerHandle, MonitorDefaultToNearest);
            var monitorInfo = new MonitorInfo { Size = Marshal.SizeOf(typeof(MonitorInfo)) };
            var compositionTarget = HwndSource.FromHwnd(handle)?.CompositionTarget;
            if (compositionTarget == null || !GetMonitorInfo(monitor, ref monitorInfo))
                return;

            // The monitor work area is in pixels, while the window and scroll viewports use DIPs.
            var workArea = monitorInfo.WorkArea;
            var available = compositionTarget.TransformFromDevice.Transform(
                new Vector(workArea.Right - workArea.Left, workArea.Bottom - workArea.Top));
            MaxWidth = Math.Floor(available.X);
            MaxHeight = Math.Floor(available.Y);
        }

        private void Configs_Loaded(object sender, RoutedEventArgs e)
        {
            Loaded -= Configs_Loaded;

            if (settingsReadFailed)
            {
                global::GameLoad.LauncherNotice.Show(this, "无法读取设置",
                    "无法读取设置文件或系统设置。");
            }

            if (fpsWriteFailed && IsVisible)
                ShowConfigWriteNotice();
        }

        private void LoadConfig()
        {
            if (!File.Exists(configPath)) return;
            try
            {
                fileLines = File.ReadAllLines(configPath).ToList();
                txtLogin.Text = GetValue("User");
                txtPassword.Password = GetValue("Password");
                chkAutoLogin.IsChecked = GetValue("AutoLoginEnable") == "1";
                double fpsValue = ToDouble(GetValue("FpsLimit"), 60);
                if (fpsValue > 120) fpsValue = 120;
                sldFpsLimit.Value = fpsValue;
                chkOpenGL.IsChecked = GetValue("UseOpenGL") == "1";
                chkHideEffect.IsChecked = GetValue("EffectSprite") == "1";
                chkHideParticle.IsChecked = GetValue("EffectParticle") == "1";
                chkHideTerrain.IsChecked = GetValue("Terrain") == "1";
                chkHideWings.IsChecked = GetValue("Wings") == "1";
                chkHideSwords.IsChecked = GetValue("Swords") == "1";
                chkHideSets.IsChecked = GetValue("Equipments") == "1";
                chkHideObjects.IsChecked = GetValue("Object") == "1";
                chkHideShadows.IsChecked = GetValue("Shadows") == "1";
                chkHideMonsters.IsChecked = GetValue("Monsters") == "1";
                chkHidePlayers.IsChecked = GetValue("Players") == "1";
                chkHideNewSkill.IsChecked = GetValue("NewSkill") == "1";
                chkVisualWings.IsChecked = GetValue("WingsLv2") == "1";
                chkMiniMounts.IsChecked = GetValue("MiniMounts") == "1";
                chkHideInterface.IsChecked = GetValue("HideInterface") == "1";
                chkSlideHelp.IsChecked = GetValue("SlideHelp") == "1";
                chkAutoAttack.IsChecked = GetValue("AutoAttack") == "1";
                chkWhisperSound.IsChecked = GetSectionValue("WhisperSound") == "1";
                LoadRegistrySettings();
            }
            catch (Exception)
            {
                settingsReadFailed = true;
            }
        }

        private void LoadRegistrySettings()
        {
            using (RegistryKey key = Registry.CurrentUser.OpenSubKey(@"Software\MuOnline\Config"))
            {
                if (key != null)
                {
                    int soundValue = (int)(key.GetValue("SoundOnOFF") ?? 1);
                    chkSound.IsChecked = soundValue == 1;
                    int musicValue = (int)(key.GetValue("MusicOnOFF") ?? 1);
                    // [AntiLagOptions] Music=1 plays. Music=0 is muted.
                    string musicFlag = GetSectionValue("Music");
                    chkMusic.IsChecked = musicValue == 1 && musicFlag != "0";
                    int windowModeValue = (int)(key.GetValue("WindowMode") ?? 0);
                    chkWindowed.IsChecked = windowModeValue == 1;
                    int resolutionValue = (int)(key.GetValue("Resolution") ?? 9);
                    if (resolutionValue >= 1 && resolutionValue <= 10)
                    {
                        cmbResolution.SelectedIndex = resolutionValue - 1;
                    }
                }
            }
        }

        private static string SectionForKey(string key)
        {
            switch (key)
            {
                case "User":
                case "Password":
                case "AutoLoginEnable":
                    return "[AutoLogin]";
                case "FpsLimit":
                    return "[FPSSystem]";
                case "UseOpenGL":
                    return "[OpenGL]";
                default:
                    return OptionsSection;
            }
        }

        private string GetValue(string key)
        {
            string section = SectionForKey(key);
            int sectionHeader = fileLines.FindIndex(line => line.Trim() == section);
            int start = sectionHeader >= 0 ? sectionHeader + 1 : 0;
            int end = fileLines.Count;
            if (sectionHeader >= 0)
            {
                for (int i = start; i < fileLines.Count; i++)
                {
                    if (IsSectionHeader(fileLines[i].Trim()))
                    {
                        end = i;
                        break;
                    }
                }
            }

            for (int i = start; i < end; i++)
            {
                if (!LineHasKey(fileLines[i], key))
                    continue;
                string trimmed = fileLines[i].Trim();
                int eq = trimmed.IndexOf('=');
                return trimmed.Substring(eq + 1).Trim();
            }

            return "";
        }

        private double ToDouble(string val, double def)
        {
            return double.TryParse(val, out double r) ? r : def;
        }

        private void ApplyRegistrySettings()
        {
            try
            {
                using (RegistryKey key = Registry.CurrentUser.CreateSubKey(@"Software\MuOnline\Config"))
                {
                    if (key == null)
                        throw new IOException();

                    int resolutionIndex = cmbResolution.SelectedIndex + 1;
                    key.SetValue("Resolution", resolutionIndex, RegistryValueKind.DWord);
                    int windowModeValue = chkWindowed.IsChecked == true ? 1 : 0;
                    key.SetValue("WindowMode", windowModeValue, RegistryValueKind.DWord);
                    int soundValue = chkSound.IsChecked == true ? 1 : 0;
                    key.SetValue("SoundOnOFF", soundValue, RegistryValueKind.DWord);
                    int volumeLevel = chkSound.IsChecked == true ? 3 : 0;
                    key.SetValue("VolumeLevel", volumeLevel, RegistryValueKind.DWord);
                    int musicValue = chkMusic.IsChecked == true ? 1 : 0;
                    key.SetValue("MusicOnOFF", musicValue, RegistryValueKind.DWord);
                }
            }
            catch (Exception)
            {
                global::GameLoad.LauncherNotice.Show(this, "无法保存显示设置",
                    "无法写入系统设置。请检查客户端的运行权限。");
            }
        }

        private void ApplyOpenGLFiles(bool enable)
        {
            try
            {
                string baseDir = AppDomain.CurrentDomain.BaseDirectory;
                string sourceDir = Path.Combine(baseDir, "Data", "Custom", "OpenGL");
                string destDir = baseDir;
                string[] files = { "OpenGL32.dll", "Settings.ini" };
                if (enable)
                {
                    bool componentMissing = false;
                    foreach (string file in files)
                    {
                        string sourceFile = Path.Combine(sourceDir, file);
                        string destFile = Path.Combine(destDir, file);
                        if (File.Exists(sourceFile))
                        {
                            File.Copy(sourceFile, destFile, true);
                        }
                        else
                        {
                            componentMissing = true;
                        }
                    }

                    if (componentMissing)
                    {
                        global::GameLoad.LauncherNotice.Show(this, "找不到 OpenGL 组件",
                            "请关闭 OpenGL 或补齐组件。");
                    }
                }
                else
                {
                    foreach (string file in files)
                    {
                        string destFile = Path.Combine(destDir, file);
                        if (File.Exists(destFile))
                        {
                            File.Delete(destFile);
                        }
                    }
                }
            }
            catch (Exception)
            {
                global::GameLoad.LauncherNotice.Show(this, "无法应用 OpenGL 设置",
                    "无法更新 OpenGL 组件。请确认客户端目录可写。");
            }
        }

        private void btnSave_Click(object sender, RoutedEventArgs e)
        {
            try
            {
                string directory = Path.GetDirectoryName(configPath);
                if (!Directory.Exists(directory))
                {
                    Directory.CreateDirectory(directory);
                }
                try
                {
                    fileLines = File.ReadAllLines(configPath).ToList();
                }
                catch (FileNotFoundException)
                {
                    fileLines = new List<string>();
                }

                if (!fileLines.Any(line => line.Trim() == OptionsSection))
                    fileLines.Add(OptionsSection);

                SetValue("User", txtLogin.Text);
                SetValue("Password", txtPassword.Password);
                SetValue("AutoLoginEnable", chkAutoLogin.IsChecked == true ? "1" : "0");
                int fpsReal = (int)sldFpsLimit.Value;
                if (fpsReal > 120) fpsReal = 120;
                SetValue("FpsLimit", fpsReal.ToString());
                SetValue("UseOpenGL", chkOpenGL.IsChecked == true ? "1" : "0");
                SetValue("EffectSprite", chkHideEffect.IsChecked == true ? "1" : "0");
                SetValue("EffectParticle", chkHideParticle.IsChecked == true ? "1" : "0");
                SetValue("Terrain", chkHideTerrain.IsChecked == true ? "1" : "0");
                SetValue("Wings", chkHideWings.IsChecked == true ? "1" : "0");
                SetValue("Swords", chkHideSwords.IsChecked == true ? "1" : "0");
                SetValue("Equipments", chkHideSets.IsChecked == true ? "1" : "0");
                SetValue("Object", chkHideObjects.IsChecked == true ? "1" : "0");
                SetValue("Shadows", chkHideShadows.IsChecked == true ? "1" : "0");
                SetValue("Monsters", chkHideMonsters.IsChecked == true ? "1" : "0");
                SetValue("Players", chkHidePlayers.IsChecked == true ? "1" : "0");
                SetValue("NewSkill", chkHideNewSkill.IsChecked == true ? "1" : "0");
                SetValue("WingsLv2", chkVisualWings.IsChecked == true ? "1" : "0");
                SetValue("MiniMounts", chkMiniMounts.IsChecked == true ? "1" : "0");
                SetValue("HideInterface", chkHideInterface.IsChecked == true ? "1" : "0");
                SetValue("SlideHelp", chkSlideHelp.IsChecked == true ? "1" : "0");
                SetValue("AutoAttack", chkAutoAttack.IsChecked == true ? "1" : "0");
                SetSectionValue("WhisperSound", chkWhisperSound.IsChecked == true ? "1" : "0");
                // Music=1 plays. Music=0 mutes. This matches the in-game option checkbox.
                SetSectionValue("Music", chkMusic.IsChecked == true ? "1" : "0");
                // Borderless is checked before WindowMode. Clear it so the registry mode applies.
                SetSectionValue("Borderless", "0");
                File.WriteAllLines(configPath, fileLines);
                ApplyRegistrySettings();
                ApplyOpenGLFiles(chkOpenGL.IsChecked == true);
                Close();
            }
            catch (Exception)
            {
                ShowConfigWriteNotice();
            }
        }

        private void ShowConfigWriteNotice()
        {
            global::GameLoad.LauncherNotice.Show(this, "无法保存设置",
                "设置文件写入失败。请确认客户端目录可写，然后重新保存。");
        }

        private void SetValue(string key, string value)
        {
            string section = SectionForKey(key);
            int sectionHeader = fileLines.FindIndex(line => line.Trim() == section);
            if (sectionHeader < 0)
            {
                if (fileLines.Count > 0 && fileLines[fileLines.Count - 1].Length > 0)
                    fileLines.Add(string.Empty);
                fileLines.Add(section);
                sectionHeader = fileLines.Count - 1;
            }

            int sectionEnd = fileLines.Count;
            for (int i = sectionHeader + 1; i < fileLines.Count; i++)
            {
                if (IsSectionHeader(fileLines[i].Trim()))
                {
                    sectionEnd = i;
                    break;
                }
            }

            for (int i = sectionHeader + 1; i < sectionEnd; i++)
            {
                if (!LineHasKey(fileLines[i], key))
                    continue;
                fileLines[i] = key + "=" + value;
                return;
            }

            fileLines.Insert(sectionEnd, key + "=" + value);
        }

        private static bool IsSectionHeader(string trimmed)
        {
            return trimmed.StartsWith("[") && trimmed.EndsWith("]") && trimmed.Length > 2;
        }

        private static bool LineHasKey(string line, string key)
        {
            string trimmed = line.Trim();
            int eq = trimmed.IndexOf('=');
            if (eq <= 0)
                return false;
            string existingKey = trimmed.Substring(0, eq).Trim();
            return string.Equals(existingKey, key, StringComparison.OrdinalIgnoreCase);
        }

        private string GetSectionValue(string key)
        {
            int sectionHeader = fileLines.FindIndex(line => line.Trim() == OptionsSection);
            if (sectionHeader < 0)
                return "";

            for (int i = sectionHeader + 1; i < fileLines.Count; i++)
            {
                string trimmed = fileLines[i].Trim();
                if (IsSectionHeader(trimmed))
                    break;
                if (!LineHasKey(fileLines[i], key))
                    continue;
                int eq = trimmed.IndexOf('=');
                return trimmed.Substring(eq + 1).Trim();
            }

            return "";
        }

        private void SetSectionValue(string key, string value)
        {
            int sectionHeader = fileLines.FindIndex(line => line.Trim() == OptionsSection);
            if (sectionHeader < 0)
            {
                if (fileLines.Count > 0 && fileLines[fileLines.Count - 1].Length > 0)
                    fileLines.Add(string.Empty);
                fileLines.Add(OptionsSection);
                sectionHeader = fileLines.Count - 1;
            }

            int sectionEnd = fileLines.Count;
            for (int i = sectionHeader + 1; i < fileLines.Count; i++)
            {
                if (IsSectionHeader(fileLines[i].Trim()))
                {
                    sectionEnd = i;
                    break;
                }
            }

            for (int i = fileLines.Count - 1; i >= 0; i--)
            {
                if (i > sectionHeader && i < sectionEnd)
                    continue;
                if (!LineHasKey(fileLines[i], key))
                    continue;

                fileLines.RemoveAt(i);
                if (i < sectionHeader)
                {
                    sectionHeader--;
                    sectionEnd--;
                }
            }

            bool found = false;
            for (int i = sectionHeader + 1; i < sectionEnd; i++)
            {
                if (!LineHasKey(fileLines[i], key))
                    continue;
                fileLines[i] = key + "=" + value;
                found = true;
            }

            if (!found)
                fileLines.Insert(sectionEnd, key + "=" + value);
        }

        private void DragArea_MouseLeftButtonDown(object sender, MouseButtonEventArgs e)
        {
            if (e.ButtonState == MouseButtonState.Pressed)
                DragMove();
        }

        private void btnClose_Click(object sender, RoutedEventArgs e)
        {
            Close();
        }
    }
}
