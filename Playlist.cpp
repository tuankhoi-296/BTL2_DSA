#include "Playlist.h"

// =======================
// Song implementation
// =======================

Song::Song(int id,
           string title,
           string artist,
           string album,
           int duration,
           int score,
           string url)
    : id(id),
      title(title),
      artist(artist),
      album(album),
      duration(duration),
      score(score),
      url(url),
      play_count(0)
{
}

std::string Song::toString() const
{
    std::ostringstream oss;
    oss << "Song[id=" << id
        << ", title=\"" << title << "\""
        << ", artist=\"" << artist << "\""
        << ", album=\"" << album << "\""
        << ", duration=" << duration
        << ", score=" << score
        << ", url=\"" << url << "\""
        << ", play_count=" << play_count
        << "]";
    return oss.str();
}

// =======================
// Playlist implementation
// =======================

Playlist::Playlist(string name)
    : name(name),
      size(0),
      currentIndex(-1)
#ifdef USE_THREADED_AVL
      ,
      currentIt(songs.endIt()),
      hasCurrent(false)
#endif
{
}

SongKey Playlist::makeKey(Song *s) const
{
    return SongKey(s->getTitle(), s->getId()); // O(1)
}

void Playlist::resetPlayback()
{
    currentIndex = -1;
#ifdef USE_THREADED_AVL
    hasCurrent = false;
    currentIt = songs.endIt();
#endif
}

int Playlist::getSize() const
{
    return size;
}

bool Playlist::empty() const
{
    return size == 0;
}

void Playlist::clear()
{
    // Dọn dẹp con trỏ bài hát trước khi dọn cây
    for (int i = 0; i < size; ++i)
    {
        delete getSong(i);
    }
    songs.clear();
    size = 0;
    resetPlayback();
}

void Playlist::addSong(Song *s)
{
    if (!s)
        return;
    SongKey key = makeKey(s);

    // Xác định xem bài mới có chèn vào trước bài đang phát không
    bool shiftIndex = false;
    if (currentIndex != -1)
    {
        Song *currPlaying = getSong(currentIndex);
        if (currPlaying && key < makeKey(currPlaying))
        {
            shiftIndex = true;
        }
    }

    if (songs.insert(key, s))
    { // QnA #13: Nếu trùng sẽ tự động ignore
        size++;
        if (shiftIndex)
        {
            currentIndex++;
        }
    }
}

void Playlist::removeSong(int index)
{
    if (index < 0 || index >= size)
        return;
    Song *s = getSong(index);
    if (!s)
        return;

    SongKey key = makeKey(s);
    songs.erase(key);
    delete s;
    size--;

    if (size == 0)
    {
        resetPlayback();
    }
    else
    {
        if (index < currentIndex)
        {
            currentIndex--;
        }
        else if (index == currentIndex)
        {
            // QnA #4 & #12: Chuyển sang phát bài kế tiếp. Nếu là bài cuối cùng, vòng về 0
            if (currentIndex >= size)
            {
                currentIndex = 0;
            }
        }

#ifdef USE_THREADED_AVL
        // Đồng bộ lại Iterator nếu nhạc vẫn đang phát
        if (currentIndex != -1)
        {
            Song *currSong = getSong(currentIndex);
            if (currSong)
            {
                currentIt = songs.findIt(makeKey(currSong));
                hasCurrent = true;
            }
        }
#endif
    }
}

Song *Playlist::getSong(int index) const
{
    if (index < 0 || index >= size)
        return nullptr;
    auto *node = songs.getNodeByIndex(index);
    return node ? node->value : nullptr;
}

// =======================
// Playing control
// =======================

Song *Playlist::playNext()
{
    if (size == 0)
        return nullptr;
#ifdef USE_THREADED_AVL
    if (!hasCurrent || currentIndex == -1)
    {
        currentIt = songs.beginIt();
        hasCurrent = true;
        currentIndex = 0;
    }
    else
    {
        ++currentIt;
        currentIndex++;
        if (currentIt.isNull() || currentIndex >= size)
        {
            // QnA #15: Xoay vòng về bài đầu
            currentIt = songs.beginIt();
            currentIndex = 0;
        }
    }
    return currentIt.value();
#else
    if (currentIndex == -1)
    {
        currentIndex = 0;
    }
    else
    {
        currentIndex = (currentIndex + 1) % size; // Xoay vòng
    }
    return getSong(currentIndex);
#endif
}

Song *Playlist::playPrevious()
{
    if (size == 0)
        return nullptr;
#ifdef USE_THREADED_AVL
    if (!hasCurrent || currentIndex == -1)
    {
        currentIt = songs.rbeginIt(); // QnA #10: Bài cuối
        hasCurrent = true;
        currentIndex = size - 1;
    }
    else
    {
        --currentIt;
        currentIndex--;
        if (currentIt.isNull() || currentIndex < 0)
        {
            // Xoay vòng về bài cuối
            currentIt = songs.rbeginIt();
            currentIndex = size - 1;
        }
    }
    return currentIt.value();
#else
    if (currentIndex == -1)
    {
        currentIndex = size - 1;
    }
    else
    {
        currentIndex = (currentIndex - 1 + size) % size; // Xoay vòng
    }
    return getSong(currentIndex);
#endif
}

// =======================
// Score-related
// =======================

int Playlist::getTotalScore()
{
    int total = 0;
    for (int i = 0; i < size; ++i)
    {
        Song *s = getSong(i);
        if (s)
            total += s->getScore();
    }
    return total;
}

bool Playlist::compareTo(const Playlist &p, int numSong)
{
    int s1 = 0;
    for (int i = 0; i < numSong && i < size; ++i)
    {
        Song *s = getSong(i);
        if (s)
            s1 += s->getScore();
    }
    int s2 = 0;
    for (int i = 0; i < numSong && i < p.getSize(); ++i)
    {
        Song *s = p.getSong(i);
        if (s)
            s2 += s->getScore();
    }
    return s1 >= s2;
}

// =======================
// Advanced playing modes
// =======================

void Playlist::playRandom(int index)
{
    if (index < 0 || index >= size)
        return;
    currentIndex = index;
#ifdef USE_THREADED_AVL
    Song *s = getSong(currentIndex);
    if (s)
    {
        currentIt = songs.findIt(makeKey(s));
        hasCurrent = true;
    }
#endif
}

int Playlist::playApproximate(int step)
{
    if (size == 0)
        return -1;

    // QnA #5 & #8: Nếu đang là -1, coi như đang ở 0
    int start = (currentIndex == -1) ? 0 : currentIndex;

    // Thuật toán xoay vòng siêu chuẩn (cân cả trường hợp step âm cực lớn)
    int newIndex = (start + step) % size;
    if (newIndex < 0)
        newIndex += size;

    playRandom(newIndex);
    return currentIndex;
}