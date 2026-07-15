#pragma once
#include <windows.h>
#include <mmsystem.h>
#include <string>
#include <vector>
#include <functional>
#include <thread>
#include <atomic>

struct TrackInfo {
    std::wstring filePath;
    std::wstring title;
    std::wstring artist;
    int durationMs = 0;
};

class MusicPlayer {
public:
    MusicPlayer();
    ~MusicPlayer();

    bool openFile(const std::wstring& filePath);
    void play();
    void pause();
    void stop();
    void togglePlayPause();
    void next();
    void previous();

    void seekTo(int positionMs);
    void setVolume(int volume);

    bool isPlaying() const;
    bool isPaused() const;
    bool isStopped() const;
    int  getPositionMs() const;
    int  getDurationMs() const;
    int  getVolume() const;
    int  getCurrentTrackIndex() const;

    void addToPlaylist(const std::wstring& filePath);
    void removeFromPlaylist(int index);
    void clearPlaylist();
    const std::vector<TrackInfo>& getPlaylist() const;
    void playTrack(int index);

    void setOnTrackChanged(std::function<void(int)> cb) { onTrackChanged = cb; }
    void setOnPositionUpdate(std::function<void(int)> cb) { onPositionUpdate = cb; }
    void setOnPlaybackEnded(std::function<void()> cb) { onPlaybackEnded = cb; }

    static std::wstring getFileName(const std::wstring& path);
    static std::wstring getFileExtension(const std::wstring& path);

private:
    void openMciDevice();
    void closeMciDevice();
    void startPositionTimer();
    void stopPositionTimer();

    std::wstring currentDeviceAlias = L"MusicPlayerMCI";
    std::vector<TrackInfo> playlist;
    int currentTrackIndex = -1;

    std::atomic<bool> playing{ false };
    std::atomic<bool> paused{ false };
    std::atomic<int> volume{ 70 };
    std::atomic<int> duration{ 0 };

    std::thread positionTimer;
    std::atomic<bool> timerRunning{ false };

    std::function<void(int)> onTrackChanged;
    std::function<void(int)> onPositionUpdate;
    std::function<void()> onPlaybackEnded;
};
