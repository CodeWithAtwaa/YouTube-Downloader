#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

string trim(const string &value) {
    size_t start = 0;
    while (start < value.size() && (value[start] == ' ' || value[start] == '\t' || value[start] == '\r' || value[start] == '\n')) {
        ++start;
    }

    size_t end = value.size();
    while (end > start && (value[end - 1] == ' ' || value[end - 1] == '\t' || value[end - 1] == '\r' || value[end - 1] == '\n')) {
        --end;
    }

    return value.substr(start, end - start);
}

string normalizeUrl(const string &rawUrl) {
    string url = trim(rawUrl);

    if (url.size() >= 2 && url.front() == '"' && url.back() == '"') {
        url = url.substr(1, url.size() - 2);
    }

    if (url.rfind("http://", 0) != 0 && url.rfind("https://", 0) != 0) {
        if (url.rfind("www.", 0) == 0 || url.rfind("t.me/", 0) == 0 || url.rfind("telegram.me/", 0) == 0) {
            url = "https://" + url;
            
        }
    }

    return trim(url);
}

int main() {
    int choice;
    string url;

    cout << "Choose download type:\n";
    cout << "1. MP4 with merged audio\n";
    cout << "2. MP3\n";
    cout << "Your choice: ";
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter video or Telegram link: ";
    getline(cin, url);

    url = normalizeUrl(url);

    if (url.empty()) {
        cout << "No link was entered.\n";
        return 1;
    }

    filesystem::create_directories("Youtube");

    string command;

    if (choice == 1) {
        int ffmpegCheck = system("ffmpeg -version >nul 2>&1");
        if (ffmpegCheck != 0) {
            cout << "\nffmpeg is required to merge audio and video into one mp4 file."
                 << " Install FFmpeg and make sure it is in PATH.\n";
            return 1;
        }

        command =
            "yt-dlp --no-playlist -f \"bestvideo[ext=mp4]+bestaudio/best[ext=mp4]\" "
            "--merge-output-format mp4 "
            "-o \"Youtube\\\\%(title)s.%(ext)s\" \""
            + url + "\"";

        cout << "\nDownloading mp4 with merged audio...\n";
    } else if (choice == 2) {
        command =
            "yt-dlp --no-playlist -x --audio-format mp3 --audio-quality 0 "
            "-o \"Youtube\\\\%(title)s.%(ext)s\" \""
            + url + "\"";

        cout << "\nDownloading mp3...\n";
    } else {
        cout << "Invalid choice. Please run the program again and select 1 or 2.\n";
        return 1;
    }

    cout << "Using link: " << url << "\n";
    int result = system(command.c_str());

    if (result == 0) {
        cout << "Download finished successfully.\n";
    } else {
        cout << "Download failed. Make sure yt-dlp is installed and in PATH, and that the link is public or directly downloadable.\n";
    }

    return 0;
}