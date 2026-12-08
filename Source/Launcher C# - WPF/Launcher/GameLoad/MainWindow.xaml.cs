using System;
using System.Diagnostics;
using System.IO;
using System.IO.Compression;
using System.Linq;
using System.Net.Http;
using System.Text.RegularExpressions;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Automation.Peers;
using System.Windows.Input;
using System.Windows.Media;

namespace GameLoad
{
    public partial class MainWindow : Window
    {
        private const string DEFAULT_UPDATE_URL = "https://update.seusite.com/update/";
        private const string BASE_URL = DEFAULT_UPDATE_URL;
        private const string INI_RELATIVE_PATH = @"Data\GameLoad\Config\Config.ini";              //Pasta que fica no Cliente/Data/GameLoad (criada de forma automática)
        private const string EXE_TO_LAUNCH = "Main.exe";                                          //Executável que o Launcher irá abrir após atualizar
        private const string UPDATE_FILE_PATTERN = @"file_update(\d+)\.zip";                      //Nome do arquivo que irá baixar do cPanel (não mexa)
        private const string MissingClientMessage = "找不到 Main.exe。请将启动器放到客户端目录。";

        private readonly HttpClient _http;
        private string _pendingUpdateNotice;
        private bool _hasClosed;
        private string _appBaseDir;
        private string _iniPath;
        private string _exeFullPath;

        private const string LINK_SITE = "https://seusite.com/";                                  //Link do botão Site
        private const string LINK_FORUM = "https://seusite.com/";                                 //Link do botão Fórum
        private const string LINK_NOTICIAS = "https://seusite.com/";                              //Link do botão Noticias
        private const string LINK_VIP = "https://seusite.com/";                                   //Link do botão Vip
        private const string LINK_DONATE = "https://seusite.com/";                                //Link do botão Donate
        private const string LINK_TOOLS = "https://seusite.com/";                                 //Link do botão Tolls (ferramentas ou downloads)

        private const string LINK_FACEBOOK = "https://www.facebook.com";                          //Link do Facebook
        private const string LINK_INSTAGRAM = "https://www.instagram.com";                        //Link do Instagram
        private const string LINK_TIKTOK = "https://whatsapp.com";                                //Link do WhatsApp
        private const string LINK_YOUTUBE = "https://www.youtube.com";                            //Link do Youtube
        private const string LINK_DISCORD = "https://discord.com";                                //Link do Discord

        public MainWindow()
        {
            var handler = new HttpClientHandler { AllowAutoRedirect = true };
            _http = new HttpClient(handler) { Timeout = TimeSpan.FromSeconds(60) };
            _http.DefaultRequestHeaders.UserAgent.ParseAdd("Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");
            InitializeComponent();
            Rect workArea = SystemParameters.WorkArea;
            double scale = Math.Min(1, Math.Min(workArea.Width / Width, workArea.Height / Height));
            Width *= scale;
            Height *= scale;

            Loaded += MainWindow_Loaded;
            Closed += (s, e) => _hasClosed = true;
        }

        private async void MainWindow_Loaded(object sender, RoutedEventArgs e)
        {
            Loaded -= MainWindow_Loaded;
            await StartUpdateProcessAsync();
        }

        private void BtnClose_Click(object sender, RoutedEventArgs e)
        {
            Close();
        }

        private void BtnMinimize_Click(object sender, RoutedEventArgs e)
        {
            WindowState = WindowState.Minimized;
        }

        private void DragArea_MouseLeftButtonDown(object sender, MouseButtonEventArgs e)
        {
            if (e.ButtonState == MouseButtonState.Pressed)
                DragMove();
        }

        private void BtnLink_Click(object sender, RoutedEventArgs e)
        {
            string url = "";
            if (sender == btnSite) url = LINK_SITE;
            else if (sender == btnForum) url = LINK_FORUM;
            else if (sender == btnNoticias) url = LINK_NOTICIAS;
            else if (sender == btnVIP) url = LINK_VIP;
            else if (sender == btnDonate) url = LINK_DONATE;
            else if (sender == btnTools) url = LINK_TOOLS;
            OpenUrl(url);
            e.Handled = true;
        }

        private void BtnSocial_Click(object sender, RoutedEventArgs e)
        {
            string url = "";
            if (sender == btnFacebook) url = LINK_FACEBOOK;
            else if (sender == btnInstagram) url = LINK_INSTAGRAM;
            else if (sender == btnTiktok) url = LINK_TIKTOK;
            else if (sender == btnYoutube) url = LINK_YOUTUBE;
            else if (sender == btnDiscord) url = LINK_DISCORD;
            OpenUrl(url);
            e.Handled = true;
        }

        private void OpenUrl(string url)
        {
            if (!string.IsNullOrEmpty(url))
            {
                try
                {
                    Process.Start(new ProcessStartInfo { FileName = url, UseShellExecute = true });
                }
                catch { }
            }
        }

        private async Task StartUpdateProcessAsync()
        {
            try
            {
                SetPhase("正在检查更新", "", "BusyBrush", indeterminate: true);
                _appBaseDir = AppDomain.CurrentDomain.BaseDirectory;
                _iniPath = Path.Combine(_appBaseDir, INI_RELATIVE_PATH);
                _exeFullPath = Path.Combine(_appBaseDir, EXE_TO_LAUNCH);
                if (BASE_URL.Equals(DEFAULT_UPDATE_URL, StringComparison.OrdinalIgnoreCase))
                {
                    if (File.Exists(_exeFullPath))
                        SetPhase("本地客户端可用", "", "ReadyBrush", canPlay: true);
                    else
                        SetMissingClient();
                    return;
                }

                int localVersion = ReadLocalVersion();
                int latestVersion = await GetLatestServerVersionAsync();
                bool needsUpdate = latestVersion > localVersion && latestVersion >= 0;
                if (needsUpdate)
                    await DownloadAndExtractLatestUpdateAsync(latestVersion);
                else
                {
                    await Task.Delay(1500);
                }

                if (File.Exists(_exeFullPath))
                    SetPhase("已就绪", "", "ReadyBrush", canPlay: true, percent: 100);
                else
                    SetMissingClient();
            }
            catch (Exception ex)
            {
                if (_hasClosed)
                    return;

                string reason = ex is TaskCanceledException
                    ? "与更新服务器的连接超时。"
                    : "无法完成客户端更新。";
                SetPhase("更新失败", reason, "ErrorBrush");
                _pendingUpdateNotice = $"{reason}\n{ex.Message}";
                ShowPendingUpdateNotice();
            }
        }

        private void btnConfig_Click(object sender, RoutedEventArgs e)
        {
            var configWindow = new GameLoad.Configs.Configs();
            configWindow.Owner = this;
            Hide();
            try
            {
                configWindow.ShowDialog();
            }
            finally
            {
                if (!_hasClosed)
                {
                    Show();
                    btnConfig.Focus();
                }
            }
            ShowPendingUpdateNotice();
        }

        private void ShowPendingUpdateNotice()
        {
            if (_pendingUpdateNotice == null || _hasClosed || !IsVisible)
                return;

            string message = _pendingUpdateNotice;
            _pendingUpdateNotice = null;
            if (LauncherNotice.Confirm(this, "更新失败", message, "重新检查"))
                Dispatcher.BeginInvoke(new Action(async () => await StartUpdateProcessAsync()));
        }

        private async void BtnPlay_Click(object sender, RoutedEventArgs e)
        {
            if (!File.Exists(_exeFullPath))
            {
                SetMissingClient();
                LauncherNotice.Show(this, "缺少客户端", MissingClientMessage);
                return;
            }

            SetPhase("正在启动游戏", "", "BusyBrush");
            try
            {
                var startInfo = new ProcessStartInfo
                {
                    FileName = _exeFullPath,
                    WorkingDirectory = _appBaseDir,
                    UseShellExecute = true
                };
                Process.Start(startInfo);
            }
            catch (Exception ex)
            {
                if (!File.Exists(_exeFullPath))
                {
                    SetMissingClient();
                    LauncherNotice.Show(this, "缺少客户端", MissingClientMessage);
                    return;
                }

                const string reason = "无法打开 Main.exe。";
                SetPhase("启动失败", reason, "ErrorBrush", canPlay: true);
                LauncherNotice.Show(this, "启动失败", $"{reason}\n{ex.Message}");
                return;
            }

            // Keep the parent process available while the client checks its launcher.
            await Task.Delay(2000);
            if (!_hasClosed)
                Close();
        }

        private int ReadLocalVersion()
        {
            if (!File.Exists(_iniPath)) return 0;
            string content = File.ReadAllText(_iniPath);
            var match = Regex.Match(content, @"update_version\s*=\s*(\d+)", RegexOptions.IgnoreCase);
            return match.Success && int.TryParse(match.Groups[1].Value, out int v) ? v : 0;
        }

        private async Task<int> GetLatestServerVersionAsync()
        {
            string html = await _http.GetStringAsync(BASE_URL);
            var regex = new Regex(UPDATE_FILE_PATTERN, RegexOptions.IgnoreCase | RegexOptions.Multiline);
            var matches = regex.Matches(html);
            int highest = -1;
            foreach (Match m in matches)
            {
                if (m.Groups.Count > 1 && int.TryParse(m.Groups[1].Value, out int num))
                    if (num > highest) highest = num;
            }
            return highest;
        }

        private async Task DownloadAndExtractLatestUpdateAsync(int version)
        {
            string zipName = $"file_update{version:D3}.zip";
            string url = BASE_URL.TrimEnd('/') + "/" + zipName;
            string tempZipPath = Path.Combine(_appBaseDir, zipName);
            SetPhase("正在下载更新", zipName, "BusyBrush", indeterminate: true);
            using (var response = await _http.GetAsync(url, HttpCompletionOption.ResponseHeadersRead))
            {
                response.EnsureSuccessStatusCode();
                long totalSize = response.Content.Headers.ContentLength.GetValueOrDefault();
                if (totalSize > 0)
                {
                    updateProgress.IsIndeterminate = false;
                    UpdateProgress(0);
                }

                long downloaded = 0;
                var stopwatch = Stopwatch.StartNew();
                long nextProgressAt = 0;
                using (var stream = await response.Content.ReadAsStreamAsync())
                using (var fs = new FileStream(tempZipPath, FileMode.Create, FileAccess.Write))
                {
                    byte[] buffer = new byte[81920];
                    int read;
                    while ((read = await stream.ReadAsync(buffer, 0, buffer.Length)) > 0)
                    {
                        await fs.WriteAsync(buffer, 0, read);
                        downloaded += read;
                        long elapsed = stopwatch.ElapsedMilliseconds;
                        if (elapsed < nextProgressAt && downloaded != totalSize)
                            continue;

                        nextProgressAt = elapsed + 100;
                        const double bytesPerMegabyte = 1024.0 * 1024.0;
                        double downloadedMb = downloaded / bytesPerMegabyte;
                        double speed = elapsed > 0 ? downloadedMb / (elapsed / 1000.0) : 0;
                        if (totalSize > 0)
                            UpdateProgress(downloaded * 100.0 / totalSize,
                                $"{downloadedMb:F2} / {totalSize / bytesPerMegabyte:F2} MB · {speed:F2} MB/s");
                        else
                            UpdateProgress(null, $"{downloadedMb:F2} MB · {speed:F2} MB/s");
                    }
                }
            }

            SetPhase("正在解压文件", "", "BusyBrush", percent: 0);
            await Task.Run(() =>
            {
                using (var zip = ZipFile.OpenRead(tempZipPath))
                {
                    int total = zip.Entries.Count(entry => !string.IsNullOrEmpty(entry.Name));
                    int done = 0;
                    var stopwatch = Stopwatch.StartNew();
                    long nextProgressAt = 0;
                    foreach (var entry in zip.Entries)
                    {
                        if (string.IsNullOrEmpty(entry.Name)) continue;
                        string destPath = Path.Combine(_appBaseDir, entry.FullName);
                        string directoryPath = Path.GetDirectoryName(destPath);
                        if (!string.IsNullOrEmpty(directoryPath))
                            Directory.CreateDirectory(directoryPath);
                        entry.ExtractToFile(destPath, true);
                        done++;

                        long elapsed = stopwatch.ElapsedMilliseconds;
                        if (elapsed < nextProgressAt && done != total)
                            continue;

                        nextProgressAt = elapsed + 100;
                        double percent = done * 100.0 / total;
                        Dispatcher.Invoke(() => UpdateProgress(percent, $"{done}/{total}"));
                    }
                }
            });
            if (File.Exists(tempZipPath))
                File.Delete(tempZipPath);
            UpdateIniVersion(version);
        }

        private void UpdateIniVersion(int newVer)
        {
            string dir = Path.GetDirectoryName(_iniPath);
            if (!Directory.Exists(dir)) Directory.CreateDirectory(dir);
            string content = File.Exists(_iniPath) ? File.ReadAllText(_iniPath) : "[Update Config]\r\n";
            var regex = new Regex(@"update_version\s*=\s*\d+", RegexOptions.IgnoreCase);
            if (regex.IsMatch(content))
                content = regex.Replace(content, $"update_version = {newVer}");
            else
                content += $"update_version = {newVer}\r\n";
            File.WriteAllText(_iniPath, content);
        }

        private void SetMissingClient()
        {
            SetPhase("缺少客户端", MissingClientMessage, "ErrorBrush");
        }

        private void SetPhase(string title, string detail, string brushKey,
            bool canPlay = false, bool indeterminate = false, double? percent = null)
        {
            txtPhase.Text = title;
            txtStatus.Text = detail;
            statusDot.Fill = (Brush)FindResource(brushKey);
            playArrow.Visibility = canPlay ? Visibility.Visible : Visibility.Collapsed;
            btnPlay.IsEnabled = canPlay;

            updateProgress.Visibility = indeterminate || percent.HasValue ? Visibility.Visible : Visibility.Hidden;
            updateProgress.IsIndeterminate = indeterminate;
            UpdateProgress(percent);

            if (AutomationPeer.ListenerExists(AutomationEvents.LiveRegionChanged))
                UIElementAutomationPeer.CreatePeerForElement(txtPhase)?.RaiseAutomationEvent(AutomationEvents.LiveRegionChanged);
        }

        private void UpdateProgress(double? percent, string metrics = "")
        {
            if (percent.HasValue)
            {
                double value = Math.Max(0, Math.Min(percent.Value, 100));
                updateProgress.Value = value;
                txtPercent.Text = $"{value:0.##}%";
            }

            txtPercent.Visibility = percent.HasValue ? Visibility.Visible : Visibility.Hidden;
            txtSpeed.Text = metrics;
        }

    }
}
