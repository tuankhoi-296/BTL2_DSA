#include "main.h"
#include "AVL.h"
#include "ThreadedAVL.h"
#include "Playlist.h"

void tc1() {
    cout << "=== TC1: Basic AVL Insertion & Traversal ===" << endl;
    AVL<int, string> tree;
    
    tree.insert(50, "Song_A");
    tree.insert(30, "Song_B");
    tree.insert(70, "Song_C");
    tree.insert(20, "Song_D");
    tree.insert(40, "Song_E");
    tree.insert(35, "Song_F"); 

    cout << "Tree size: " << tree.size() << endl;
    
    list<int> asc = tree.ascendingList();
    cout << "Ascending keys: ";
    for (int key : asc) {
        cout << key << " ";
    }
    cout << endl; 
}

void tc2() {
    cout << "=== TC2: AVL Deletion (Node with 2 children) ===" << endl;
    AVL<int, string> tree;
    tree.insert(50, "A");
    tree.insert(30, "B");
    tree.insert(70, "C");
    tree.insert(20, "D");
    tree.insert(40, "E");
    tree.insert(60, "F");
    tree.insert(80, "G");

    bool removed = tree.erase(30);
    cout << "Removed 30? " << (removed ? "Yes" : "No") << endl;

    list<int> asc = tree.ascendingList();
    cout << "Ascending keys after erase: ";
    for (int key : asc) {
        cout << key << " ";
    }
    cout << endl;
}

void tc3() {
    cout << "=== TC3: Playlist Add & Get (Alphabetical Order) ===" << endl;
    Playlist p("My Favorites");
    
    p.addSong(new Song(1, "Shape of You", "Ed Sheeran", "Divide", 233, 5, "url1"));
    p.addSong(new Song(2, "Blinding Lights", "The Weeknd", "After Hours", 200, 4, "url2"));
    p.addSong(new Song(3, "Levitating", "Dua Lipa", "Future Nostalgia", 203, 5, "url3"));
    p.addSong(new Song(4, "Blinding Lights", "Cover Artist", "Cover Album", 190, 3, "url4")); // Cùng title, khác ID

    cout << "Playlist size: " << p.getSize() << endl;
    
    for (int i = 0; i < p.getSize(); i++) {
        Song* s = p.getSong(i);
        if (s) {
            cout << i << ": " << s->toString() << endl;
        }
    }
}


void tc4() {
    cout << "=== TC4: Playlist Continuous Playback ===" << endl;
    Playlist p("Pop Hits");
    p.addSong(new Song(1, "Shape of You", "Ed Sheeran", "-", 233, 5, "-"));
    p.addSong(new Song(2, "Blinding Lights", "The Weeknd", "-", 200, 4, "-"));
    p.addSong(new Song(3, "Levitating", "Dua Lipa", "-", 203, 5, "-"));

    Song* current = p.playNext(); 
    if (current) cout << "Playing Next: " << current->toString() << endl;
    
    current = p.playNext(); 
    if (current) cout << "Playing Next: " << current->toString() << endl;
    
    current = p.playPrevious(); 
    if (current) cout << "Playing Prev: " << current->toString() << endl;
}

void tc5() {
    cout << "=== TC5: Playlist Advanced Operations ===" << endl;
    
    Playlist p1("Acoustic");
    p1.addSong(new Song(1, "A Song", "A1", "-", 100, 4, "-")); 
    p1.addSong(new Song(2, "B Song", "A1", "-", 100, 5, "-")); 
    p1.addSong(new Song(3, "C Song", "A1", "-", 100, 3, "-")); 

    Playlist p2("Rock");
    p2.addSong(new Song(4, "A Song", "A2", "-", 100, 3, "-")); 
    p2.addSong(new Song(5, "B Song", "A2", "-", 100, 4, "-"));
    p2.addSong(new Song(6, "Z Song", "A2", "-", 100, 5, "-"));

    cout << "P1 Total Score: " << p1.getTotalScore() << endl;
    cout << "P2 Total Score: " << p2.getTotalScore() << endl;
    
    bool isGreaterOrEqual = p1.compareTo(p2, 2);
    cout << "P1 >= P2 (for first 2 songs)? " << (isGreaterOrEqual ? "Yes" : "No") << endl; 
}

// ===================================================================
// CÁC TEST CASE BỔ SUNG QUÉT EDGE CASES (Q&A VÀ ĐẶC TẢ)
// ===================================================================

void tc6()
{
    cout << "=== TC6: AVL Edge Cases (Rotations & Root/Leaf Deletion) ===" << endl;
    AVL<int, string> tree;

    // Test chèn trùng lặp (Duplicate)
    tree.insert(50, "Root");
    bool dup = tree.insert(50, "Duplicate");
    cout << "Insert duplicate 50? " << (dup ? "Yes" : "No") << " | Size: " << tree.size() << endl;

    // Test ép cây quay kép (Double Rotation: Left-Right và Right-Left)
    tree.insert(30, "L");
    tree.insert(70, "R");
    tree.insert(20, "LL");
    tree.insert(40, "LR");   // Chuẩn bị cho Left-Right
    tree.insert(35, "LR-L"); // Gây mất cân bằng, ép quay kép

    cout << "Tree size after inserts: " << tree.size() << endl;

    // Xóa Root (node có 2 con, là node gốc)
    tree.erase(50);
    cout << "After deleting root (50), ascending: ";
    for (int k : tree.ascendingList())
        cout << k << " ";
    cout << endl;

    // Xóa Leaf (node lá) và Node 1 con
    tree.erase(20);
    tree.erase(35);
    cout << "After deleting leaves (20, 35), ascending: ";
    for (int k : tree.ascendingList())
        cout << k << " ";
    cout << endl;
    cout << "--------------------" << endl;
}

void tc7()
{
    cout << "=== TC7: ThreadedAVL Iterators & Head/Tail Updates ===" << endl;
#ifdef USE_THREADED_AVL
    ThreadedAVL<int, string> tTree;
    tTree.insert(100, "A");
    tTree.insert(50, "B");
    tTree.insert(150, "C");

    cout << "Head is: " << (tTree.getHead() ? to_string(tTree.getHead()->key) : "NULL") << endl;
    cout << "Tail is: " << (tTree.getTail() ? to_string(tTree.getTail()->key) : "NULL") << endl;

    // Xóa Head và Tail hiện tại để xem con trỏ có cập nhật đúng không (QnA update)
    tTree.erase(50);
    tTree.erase(150);

    cout << "After deleting min and max..." << endl;
    cout << "New Head is: " << (tTree.getHead() ? to_string(tTree.getHead()->key) : "NULL") << endl;
    cout << "New Tail is: " << (tTree.getTail() ? to_string(tTree.getTail()->key) : "NULL") << endl;

    // Test bộ Iterator
    cout << "Forward iterate: ";
    for (auto it = tTree.beginIt(); it != tTree.endIt(); ++it)
    {
        cout << it.key() << " ";
    }
    cout << endl;
#else
    cout << "Skipped. Compile with -DUSE_THREADED_AVL to run this test." << endl;
#endif
    cout << "--------------------" << endl;
}

void tc8()
{
    cout << "=== TC8: Playlist Index Shifting on Deletion (QnA #4, #12, #18) ===" << endl;
    Playlist p("Indie");
    p.addSong(new Song(1, "A Song", "A", "-", 100, 5, "-")); // Index 0
    p.addSong(new Song(2, "B Song", "B", "-", 100, 5, "-")); // Index 1
    p.addSong(new Song(3, "C Song", "C", "-", 100, 5, "-")); // Index 2
    p.addSong(new Song(4, "D Song", "D", "-", 100, 5, "-")); // Index 3

    // Chơi bài B (Index 1)
    p.playRandom(1);
    cout << "Currently playing: " << p.getSong(1)->getTitle() << endl;

    // Xóa bài A (Index 0) -> Bài đứng trước bài đang phát (QnA #18)
    // Lúc này currentIndex phải tự lùi về 0 để vẫn trỏ vào "B Song"
    p.removeSong(0);
    Song *curr = p.playNext(); // Đang ở B (idx 0), next sẽ lên C (idx 1)
    if (curr)
        cout << "Next after deleting previous: " << curr->getTitle() << endl;

    // Chơi bài cuối (D Song - lúc này là index 2)
    p.playRandom(2);
    // Xóa bài đang phát và là bài cuối cùng (QnA #4, #12) -> Phải xoay vòng về đầu tiên
    p.removeSong(2);
    curr = p.playNext(); // Vì đã vòng về đầu (B Song, idx 0), next sẽ là C Song (idx 1)
    if (curr)
        cout << "Next after deleting playing-last-song: " << curr->getTitle() << endl;

    cout << "--------------------" << endl;
}

void tc9()
{
    cout << "=== TC9: Playlist Wrap-Around & Approximate (QnA #5, #8, #10, #15) ===" << endl;
    Playlist p("Lo-Fi");
    p.addSong(new Song(1, "Track 1", "A", "-", 100, 5, "-")); // Index 0
    p.addSong(new Song(2, "Track 2", "B", "-", 100, 5, "-")); // Index 1
    p.addSong(new Song(3, "Track 3", "C", "-", 100, 5, "-")); // Index 2

    // Trạng thái -1: playPrevious sẽ lấy bài cuối (Track 3)
    Song *s1 = p.playPrevious();
    if (s1)
        cout << "playPrev from -1: " << s1->getTitle() << endl;

    p.clear();
    p.addSong(new Song(1, "Track 1", "A", "-", 100, 5, "-"));
    p.addSong(new Song(2, "Track 2", "B", "-", 100, 5, "-"));
    p.addSong(new Song(3, "Track 3", "C", "-", 100, 5, "-"));

    // Trạng thái -1: playNext sẽ lấy bài đầu (Track 1)
    Song *s2 = p.playNext();
    if (s2)
        cout << "playNext from -1: " << s2->getTitle() << endl;

    // Test Approximate với số âm lớn (kiểm tra lỗi chia modulo của C++)
    int idx = p.playApproximate(-10); // Đang ở 0, -10 bước trong list 3 bài -> (-10 % 3 = -1). Xoay vòng thành index 2 (Track 3)
    cout << "playApproximate(-10) from index 0 leads to index: " << idx << " (" << (p.getSong(idx) ? p.getSong(idx)->getTitle() : "NULL") << ")" << endl;

    cout << "--------------------" << endl;

}

void tc10()
{
    cout << "=== TC10: Memory Leak Stress Test ===" << endl;

    // Tạo một scope (phạm vi) giả để test xem khi thoát scope, bộ nhớ có bị rò rỉ không
    {
        Playlist p("Stress Test");

        // 1. Cấp phát động 10,000 bài hát
        for (int i = 0; i < 10000; i++)
        {
            p.addSong(new Song(i, "Title " + to_string(i), "Artist", "Album", 200, 5, "url"));
        }
        cout << "Added 10,000 songs dynamically. Size = " << p.getSize() << endl;

        // 2. Xóa xen kẽ 5,000 bài hát (Test độ mượt của hàm removeSong)
        for (int i = 9999; i >= 0; i -= 2)
        {
            p.removeSong(i);
        }
        cout << "Removed 5,000 songs. Size = " << p.getSize() << endl;

        // 3. Clear toàn bộ phần còn lại
        p.clear();
        cout << "Called clear(). Size = " << p.getSize() << endl;
    }
    // Khi thoát khỏi ngoặc nhọn này, object 'p' sẽ bị hủy.
    // Nếu chúng ta không quản lý tốt, 10,000 con trỏ Song* sẽ trở thành rác (leak).

    cout << "TC10 Finished! If no red warnings appear below, your memory is CLEAN." << endl;
    cout << "--------------------" << endl;
}
// Cập nhật lại hàm main
int main()
{
    tc1();
    tc2();
    tc3();
    tc4();
    tc5();
    // Bật các test mới
    tc6();
    tc7();
    tc8();
    tc9();
    tc10();
    return 0;
}