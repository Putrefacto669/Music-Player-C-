#include "PlaylistView.h"

PlaylistView::PlaylistView() {}

PlaylistView::~PlaylistView() {}

void PlaylistView::setRect(RECT rc) { rect = rc; }

void PlaylistView::setItems(const std::vector<PlaylistItem>& items) {
    this->items = items;
    updateScrollRange();
}

void PlaylistView::setCurrentPlaying(int index) {
    currentIndex = index;
}

void PlaylistView::setScrollOffset(int offset) {
    scrollOffset = offset;
}

int PlaylistView::getItemAtPoint(int x, int y) const {
    if (items.empty()) return -1;
    int contentHeight = (int)items.size() * itemHeight;
    int viewHeight = rect.bottom - rect.top - 40;
    if (contentHeight <= viewHeight) {
        if (x >= rect.left && x <= rect.right && y >= rect.top + 40 && y <= rect.bottom) {
            int idx = (y - rect.top - 40 + scrollOffset) / itemHeight;
            if (idx >= 0 && idx < (int)items.size()) return idx;
        }
    } else {
        if (x >= rect.left && x <= rect.right - 8 && y >= rect.top + 40 && y <= rect.bottom) {
            int idx = (y - rect.top - 40 + scrollOffset) / itemHeight;
            if (idx >= 0 && idx < (int)items.size()) return idx;
        }
    }
    return -1;
}

void PlaylistView::onMouseMove(int x, int y) {
    hoveredIndex = getItemAtPoint(x, y);
}

void PlaylistView::onMouseDown(int x, int y) {
    clickedIndex = getItemAtPoint(x, y);
}

void PlaylistView::onMouseWheel(int delta) {
    int contentHeight = (int)items.size() * itemHeight;
    int viewHeight = rect.bottom - rect.top - 40;
    int maxScroll = max(0, contentHeight - viewHeight);
    scrollOffset -= delta * 3;
    scrollOffset = max(0, min(scrollOffset, maxScroll));
}

void PlaylistView::updateScrollRange() {
    scrollOffset = 0;
}

void PlaylistView::drawItem(HDC hdc, int index, RECT itemRect, bool isHovered, bool isPlaying) {
    bool isCurrentTrack = (index == currentIndex);

    if (isCurrentTrack) {
        HBRUSH accentBrush = CreateSolidBrush(Theme::ACCENT_PRIMARY);
        Theme::FillRoundRect(hdc, itemRect, 6, Theme::ACCENT_PRIMARY);
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, Theme::TEXT_PRIMARY);
    } else if (isHovered) {
        Theme::FillRoundRect(hdc, itemRect, 6, Theme::BG_HOVER);
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, Theme::TEXT_PRIMARY);
    } else {
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, Theme::TEXT_PRIMARY);
    }

    HFONT titleFont = Theme::GetFontRegular();
    HFONT oldFont = (HFONT)SelectObject(hdc, titleFont);

    RECT textRect = itemRect;
    textRect.left += 48;
    textRect.right -= 90;
    textRect.bottom = textRect.top + (itemRect.bottom - itemRect.top) / 2;

    if (index < (int)items.size()) {
        std::wstring numStr = std::to_wstring(index + 1);
        RECT numRect = { itemRect.left + 12, itemRect.top, itemRect.left + 42, itemRect.bottom };
        SetTextColor(hdc, isCurrentTrack ? Theme::TEXT_PRIMARY : Theme::TEXT_SECONDARY);
        DrawTextW(hdc, numStr.c_str(), -1, &numRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

        SetTextColor(hdc, isCurrentTrack ? Theme::TEXT_PRIMARY : Theme::TEXT_PRIMARY);
        DrawTextW(hdc, items[index].title.c_str(), -1, &textRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

        RECT durRect = { itemRect.right - 80, itemRect.top, itemRect.right - 12, itemRect.bottom };
        SetTextColor(hdc, isCurrentTrack ? Theme::TEXT_PRIMARY : Theme::TEXT_SECONDARY);
        DrawTextW(hdc, items[index].duration.c_str(), -1, &durRect, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    }

    SelectObject(hdc, oldFont);
    DeleteObject(titleFont);

    if (isCurrentTrack) {
        RECT accentBar = { itemRect.left, itemRect.top + 4, itemRect.left + 4, itemRect.bottom - 4 };
        HBRUSH barBrush = CreateSolidBrush(Theme::TEXT_PRIMARY);
        FillRect(hdc, &accentBar, barBrush);
        DeleteObject(barBrush);
    }
}

void PlaylistView::onPaint(HDC hdc, RECT paintRect) {
    RECT headerRect = rect;
    headerRect.bottom = headerRect.top + 40;

    HBRUSH bgBrush = CreateSolidBrush(Theme::BG_DARK);
    FillRect(hdc, &rect, bgBrush);
    DeleteObject(bgBrush);

    HFONT headerFont = Theme::GetFontBold();
    SelectObject(hdc, headerFont);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, Theme::TEXT_PRIMARY);

    RECT hdrText = headerRect;
    hdrText.left += 16;
    DrawTextW(hdc, L"Cola de Reproduccion", -1, &hdrText, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    wchar_t countStr[32];
    _snwprintf_s(countStr, 32, L"%d canciones", (int)items.size());
    HFONT smallFont = Theme::GetFontSmall();
    SelectObject(hdc, smallFont);
    SetTextColor(hdc, Theme::TEXT_SECONDARY);
    RECT countRect = headerRect;
    countRect.right -= 16;
    DrawTextW(hdc, countStr, -1, &countRect, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, headerFont);

    RECT lineRect = { rect.left, headerRect.bottom - 1, rect.right, headerRect.bottom };
    HBRUSH lineBrush = CreateSolidBrush(Theme::BORDER);
    FillRect(hdc, &lineRect, lineBrush);
    DeleteObject(lineBrush);

    int contentTop = headerRect.bottom;
    int contentHeight = rect.bottom - contentTop;

    HRGN clipRgn = CreateRectRgn(contentTop, rect.left, rect.bottom, rect.right);
    SelectClipRgn(hdc, clipRgn);

    int startIndex = scrollOffset / itemHeight;
    int endIndex = min((int)items.size(), startIndex + (contentHeight / itemHeight) + 2);

    for (int i = startIndex; i < endIndex; i++) {
        RECT itemRect = { rect.left, contentTop + i * itemHeight - scrollOffset, rect.right, contentTop + (i + 1) * itemHeight - scrollOffset };
        if (itemRect.bottom > contentTop && itemRect.top < rect.bottom) {
            drawItem(hdc, i, itemRect, i == hoveredIndex, i == currentIndex);
        }
    }

    SelectClipRgn(hdc, NULL);
    DeleteObject(clipRgn);

    if ((int)items.size() * itemHeight > contentHeight && contentHeight > 0) {
        int totalH = (int)items.size() * itemHeight;
        int scrollBarH = max(30, contentHeight * contentHeight / totalH);
        int scrollBarY = contentTop + (int)((float)scrollOffset / (float)(totalH - contentHeight) * (float)(contentHeight - scrollBarH));

        RECT scrollBg = { rect.right - 8, contentTop, rect.right, rect.bottom };
        HBRUSH scrollBgBrush = CreateSolidBrush(Theme::SCROLLBAR_BG);
        FillRect(hdc, &scrollBg, scrollBgBrush);
        DeleteObject(scrollBgBrush);

        RECT scrollFg = { rect.right - 6, scrollBarY, rect.right - 2, scrollBarY + scrollBarH };
        HBRUSH scrollFgBrush = CreateSolidBrush(Theme::SCROLLBAR_FG);
        Theme::FillRoundRect(hdc, scrollFg, 2, Theme::SCROLLBAR_FG);
        DeleteObject(scrollFgBrush);
    }
}
