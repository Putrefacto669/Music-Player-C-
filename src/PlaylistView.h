#pragma once
#include "Theme.h"
#include <vector>
#include <string>

struct PlaylistItem {
    std::wstring title;
    std::wstring duration;
    bool isPlaying = false;
};

class PlaylistView {
public:
    PlaylistView();
    ~PlaylistView();

    void setRect(RECT rc);
    void setItems(const std::vector<PlaylistItem>& items);
    void setCurrentPlaying(int index);
    void setScrollOffset(int offset);

    void onMouseMove(int x, int y);
    void onMouseDown(int x, int y);
    void onMouseWheel(int delta);
    void onPaint(HDC hdc, RECT paintRect);

    int getHoveredIndex() const { return hoveredIndex; }
    int getClickedIndex() const { return clickedIndex; }

    void addItem(const std::wstring& title, const std::wstring& duration, bool playing = false);
    void clear();
    int getItemCount() const { return (int)items.size(); }

private:
    void drawItem(HDC hdc, int index, RECT itemRect, bool isHovered, bool isPlaying);
    int getItemAtPoint(int x, int y) const;
    void updateScrollRange();

    RECT rect = {};
    std::vector<PlaylistItem> items;
    int hoveredIndex = -1;
    int clickedIndex = -1;
    int currentIndex = -1;
    int scrollOffset = 0;
    int itemHeight = 48;
    int hoveredColumn = -1;
};
