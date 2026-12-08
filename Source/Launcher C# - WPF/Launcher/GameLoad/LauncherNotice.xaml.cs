using System.Windows;
using System.Windows.Interop;
using System.Windows.Input;

namespace GameLoad
{
    public partial class LauncherNotice : Window
    {
        private LauncherNotice(string title, string message, string actionText)
        {
            InitializeComponent();
            Title = title;
            NoticeHeading.Text = title;
            NoticeBody.Text = message;
            ConfirmButton.Content = actionText;
            ContentRendered += (sender, e) => Keyboard.Focus(ConfirmButton);
        }

        internal static void Show(Window owner, string title, string message, string actionText = "知道了")
        {
            Create(owner, title, message, actionText).ShowDialog();
        }

        internal static bool Confirm(Window owner, string title, string message, string actionText)
        {
            var notice = Create(owner, title, message, actionText);
            notice.ConfirmButton.IsCancel = false;
            notice.DismissButton.Visibility = Visibility.Visible;
            return notice.ShowDialog() == true;
        }

        private static LauncherNotice Create(Window owner, string title, string message, string actionText)
        {
            var notice = new LauncherNotice(title, message, actionText);
            if (owner != null && new WindowInteropHelper(owner).Handle != System.IntPtr.Zero)
            {
                notice.Owner = owner;
            }
            else
            {
                notice.WindowStartupLocation = WindowStartupLocation.CenterScreen;
            }

            return notice;
        }

        private void ConfirmButton_Click(object sender, RoutedEventArgs e)
        {
            DialogResult = true;
        }
    }
}
