#include "MusicPlayer.h"
#include <algorithm>
#include <filesystem>
#include <shlwapi.h>
#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "shlwapi.lib")

MusicPlayer::MusicPlayer() {
    openMciDevice();
}

MusicPlayer::~MusicPlayer() {
    stopPositionTimer();
    stop();
    closeMciDevice();
}

std::wstring MusicPlayer::getFileName(const std::wstring& path) {
    size_t pos = path.find_last_of(L"\\/");
    if (pos != std::wstring::npos)
        return path.substr(pos + 1);
    return path;
}

std::wstring MusicPlayer::getFileExtension(const std::wstring& path) {
    std::wstring name = getFileName(path);
    size_t pos = name.find_last_of(L'.');
    if (pos != std::wstring::npos) {
        std::wstring ext = name.substr(pos);
        std::transform(ext.begin(), ext.end(), ext.begin(), ::towlower);
        return ext;
    }
    return L"";
}

void MusicPlayer::openMciDevice() {
    MCI_OPEN_PARMS mciOpen = {};
    mciOpen.lpstrDeviceType = nullptr;
    mciOpen.lpstrElementName = L"";
    mciSendCommand(0, MCI_OPEN, MCI_OPEN_TYPE | MCI_OPEN_ELEMENT | MCI_WAIT,
        (DWORD_PTR)&mciOpen);
    currentDeviceAlias = L"MusicPlayerMCI";
}

void MusicPlayer::closeMciDevice() {
    MCI_GENERIC_PARMS mciGeneric = {};
    mciSendCommand(1, MCI_CLOSE, MCI_WAIT, (DWORD_PTR)&mciGeneric);
}

bool MusicPlayer::openFile(const std::wstring& filePath) {
    stopPositionTimer();
    if (playing || paused) {
        mciSendStringW(L"close MusicPlayerMCI", nullptr, 0, nullptr);
    }

    std::wstring cmd = L"open \"" + filePath + L"\" type mpegvideo alias MusicPlayerMCI";
    UINT result = mciSendStringW(cmd.c_str(), nullptr, 0, nullptr);

    if (result != 0) {
        std::wstring cmd2 = L"open \"" + filePath + L"\" type waveaudio alias MusicPlayerMCI";
        result = mciSendStringW(cmd2.c_str(), nullptr, 0, nullptr);
        if (result != 0) return false;
    }

    mciSendStringW(L"set MusicPlayerMCI time format milliseconds", nullptr, 0, nullptr);
    setVolume(volume);

    wchar_t lenBuf[32] = {};
    mciSendStringW(L"status MusicPlayerMCI length", lenBuf, 32, nullptr);
    duration = _wtoi(lenBuf);

    playing = false;
    paused = false;
    return true;
}

void MusicPlayer::play() {
    if (currentTrackIndex < 0 || playlist.empty()) return;

    if (paused) {
        mciSendCommand(1, MCI_RESUME, 0, 0);
        paused = false;
        playing = true;
        startPositionTimer();
        return;
    }

    UINT result = mciSendStringW(L"play MusicPlayerMCI", nullptr, 0, nullptr);
    if (result == 0) {
        playing = true;
        paused = false;
        startPositionTimer();
    }
}

void MusicPlayer::pause() {
    if (playing) {
        mciSendCommand(1, MCI_PAUSE, 0, 0);
        playing = false;
        paused = true;
        stopPositionTimer();
    }
}

void MusicPlayer::stop() {
    mciSendStringW(L"stop MusicPlayerMCI", nullptr, 0, nullptr);
    mciSendStringW(L"seek MusicPlayerMCI to start", nullptr, 0, nullptr);
    playing = false;
    paused = false;
    stopPositionTimer();
}

void MusicPlayer::togglePlayPause() {
    if (playing) pause();
    else play();
}

void MusicPlayer::next() {
    if (playlist.empty()) return;
    int nextIdx = currentTrackIndex + 1;
    if (nextIdx >= (int)playlist.size()) nextIdx = 0;
    playTrack(nextIdx);
}

void MusicPlayer::previous() {
    if (playlist.empty()) return;
    int prevIdx = currentTrackIndex - 1;
    if (prevIdx < 0) prevIdx = (int)playlist.size() - 1;
    playTrack(prevIdx);
}

void MusicPlayer::playTrack(int index) {
    if (index < 0 || index >= (int)playlist.size()) return;
    currentTrackIndex = index;

    if (openFile(playlist[index].filePath)) {
        play();
        if (onTrackChanged) onTrackChanged(index);
    }
}

void MusicPlayer::seekTo(int positionMs) {
    wchar_t cmd[128];
    _snwprintf_s(cmd, 128, L"seek MusicPlayerMCI to %d", positionMs);
    mciSendStringW(cmd, nullptr, 0, nullptr);
    if (playing) {
        mciSendStringW(L"play MusicPlayerMCI", nullptr, 0, nullptr);
    }
}

void MusicPlayer::setVolume(int vol) {
    vol = max(0, min(100, vol));
    volume = vol;
    int mciVol = vol * 10;
    wchar_t cmd[64];
    _snwprintf_s(cmd, 64, L"set MusicPlayerMCI audio volume to %d", mciVol);
    mciSendStringW(cmd, nullptr, 0, nullptr);
}

bool MusicPlayer::isPlaying() const { return playing; }
bool MusicPlayer::isPaused() const  { return paused; }
bool MusicPlayer::isStopped() const { return !playing && !paused; }
int  MusicPlayer::getVolume() const { return volume; }
int  MusicPlayer::getCurrentTrackIndex() const { return currentTrackIndex; }
const std::vector<TrackInfo>& MusicPlayer::getPlaylist() const { return playlist; }

int MusicPlayer::getPositionMs() const {
    wchar_t buf[32] = {};
    mciSendStringW(L"status MusicPlayerMCI position", buf, 32, nullptr);
    return _wtoi(buf);
}

int MusicPlayer::getDurationMs() const {
    return duration;
}

void MusicPlayer::addToPlaylist(const std::wstring& filePath) {
    TrackInfo track;
    track.filePath = filePath;
    std::wstring name = getFileName(filePath);
    size_t dotPos = name.find_last_of(L'.');
    if (dotPos != std::wstring::npos)
        name = name.substr(0, dotPos);
    track.title = name;
    track.artist = L"";
    playlist.push_back(track);
}

void MusicPlayer::removeFromPlaylist(int index) {
    if (index >= 0 && index < (int)playlist.size()) {
        playlist.erase(playlist.begin() + index);
        if (currentTrackIndex == index) {
            stop();
            currentTrackIndex = min(index, (int)playlist.size() - 1);
        } else if (currentTrackIndex > index) {
            currentTrackIndex--;
        }
    }
}

void MusicPlayer::clearPlaylist() {
    stop();
    playlist.clear();
    currentTrackIndex = -1;
}

void MusicPlayer::startPositionTimer() {
    stopPositionTimer();
    timerRunning = true;
    positionTimer = std::thread([this]() {
        while (timerRunning) {
            if (onPositionUpdate) {
                onPositionUpdate(getPositionMs());
            }
            if (playing && !paused) {
                wchar_t statusBuf[64] = {};
                mciSendStringW(L"status MusicPlayerMCI mode", statusBuf, 64, nullptr);
                std::wstring mode = statusBuf;
                if (mode == L"stopped") {
                    playing = false;
                    paused = false;
                    if (onPlaybackEnded) onPlaybackEnded();
                    break;
                }
            }
            Sleep(250);
        }
    });
}

void MusicPlayer::stopPositionTimer() {
    timerRunning = false;
    if (positionTimer.joinable()) {
        positionTimer.join();
    }
}
