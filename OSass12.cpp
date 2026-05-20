#include <iostream>
using namespace std;

// ---------------- PAGING ----------------
void paging() {
    int n, page_size, logical_address;

    cout << "\n--- PAGING ---\n";
    cout << "Enter number of pages: ";
    cin >> n;

    int page_table[n];

    cout << "Enter frame numbers:\n";
    for (int i = 0; i < n; i++) {
        cout << "Page " << i << " -> Frame: ";
        cin >> page_table[i];
    }

    cout << "Enter page size: ";
    cin >> page_size;

    cout << "Enter logical address: ";
    cin >> logical_address;

    int page_no = logical_address / page_size;
    int offset = logical_address % page_size;

    if (page_no >= n) {
        cout << "Invalid Page Number!\n";
        return;
    }

    int frame_no = page_table[page_no];
    int physical_address = frame_no * page_size + offset;

    cout << "Page Number: " << page_no << endl;
    cout << "Offset: " << offset << endl;
    cout << "Frame Number: " << frame_no << endl;
    cout << "Physical Address: " << physical_address << endl;
}

// ---------------- SEGMENTATION ----------------
void segmentation() {
    int n;

    cout << "\n--- SEGMENTATION ---\n";
    cout << "Enter number of segments: ";
    cin >> n;

    int base[n], limit[n];

    cout << "Enter base and limit:\n";
    for (int i = 0; i < n; i++) {
        cout << "Segment " << i << " Base: ";
        cin >> base[i];
        cout << "Segment " << i << " Limit: ";
        cin >> limit[i];
    }

    int segment_no, offset;

    cout << "Enter segment number: ";
    cin >> segment_no;

    cout << "Enter offset: ";
    cin >> offset;

    if (segment_no >= n) {
        cout << "Invalid Segment Number!\n";
        return;
    }

    if (offset >= limit[segment_no]) {
        cout << "Segmentation Fault! Offset exceeds limit.\n";
    } else {
        int physical_address = base[segment_no] + offset;
        cout << "Physical Address: " << physical_address << endl;
    }
}

// ---------------- MAIN MENU ----------------
int main() {
    int choice;

    do {
        cout << "\n===== MEMORY MANAGEMENT MENU =====\n";
        cout << "1. Paging\n";
        cout << "2. Segmentation\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                paging();
                break;
            case 2:
                segmentation();
                break;
            case 3:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 3);

    return 0;
}