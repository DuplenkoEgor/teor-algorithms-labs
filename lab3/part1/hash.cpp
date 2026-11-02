#include <iostream>
#include <string>

using namespace std;

struct chanel
{
    string chanel_name;
    string program_name;
    int time;
    chanel *next;
};

int basket_quantity = 7;
chanel** table = new chanel*[basket_quantity]();

int get_hash(const string& name, int size) {
    int sum = 0;
    for (int i = 0; i < name.length(); i++) {
        unsigned char letter = name[i];
        sum += letter;
    }
    return sum % size;
}

chanel* find(const string& name) {
    chanel* cur = table[get_hash(name, basket_quantity)];
    while (cur != nullptr) {
        if (cur->chanel_name == name) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

void insert(const string& ch_name, const string& prog_name, int user_time) {
    if (find(ch_name) != nullptr) {
        cout << "Channel already exists\n";
        return;
    }
    chanel* new_chanel = new chanel;
    new_chanel->chanel_name = ch_name;
    new_chanel->program_name = prog_name;
    new_chanel->time = user_time;

    int id = get_hash(ch_name, basket_quantity);
    new_chanel->next = table[id];
    table[id] = new_chanel;
    cout << "Added to bucket " << id << "\n";
}

void edit_elem(const string& ch_name, const string& prog_name, int user_time) {
    chanel* c = find(ch_name);
    if (c == nullptr) {
        cout << "Not found\n";
        return;
    }
    c->program_name = prog_name;
    c->time = user_time;
    cout << "Updated\n";
}

void del_elem(const string& ch_name) {
    int id = get_hash(ch_name, basket_quantity);
    chanel* cur = table[id];
    chanel* prev = nullptr;
    while (cur != nullptr) {
        if (cur->chanel_name == ch_name) {
            if (prev == nullptr) {
                table[id] = cur->next;
            } else {
                prev->next = cur->next;
            }
            delete cur;
            cout << "Deleted\n";
            return;
        }
        prev = cur;
        cur = cur->next;
    }
    cout << "Not found\n";
}

void print_table() {
    for (int i = 0; i < basket_quantity; i++) {
        cout << "[" << i << "]: ";
        chanel* cur = table[i];
        while (cur != nullptr) {
            cout << cur->chanel_name << " | " << cur->program_name << " | " << cur->time << "  ->  ";
            cur = cur->next;
        }
        cout << "nullptr" << endl;
    }
}

void rehash(int new_size) {
    if (new_size <= 0) {
        cout << "Invalid size\n";
        return;
    }
    chanel** new_table = new chanel*[new_size]();

    for (int i = 0; i < basket_quantity; i++) {
        chanel* cur = table[i];
        while (cur != nullptr) {
            chanel* next = cur->next;
            int id = get_hash(cur->chanel_name, new_size);
            cur->next = new_table[id];
            new_table[id] = cur;
            cur = next;
        }
    }

    delete[] table;
    table = new_table;
    basket_quantity = new_size;
    cout << "Rehashed, buckets: " << basket_quantity << "\n";
}

int main() {
    int choise;
    do
    {
        cout << "--- MENU ---" << endl;
        cout << "Add channel (1)" << endl;
        cout << "Edit channel (2)" << endl;
        cout << "Delete channel (3)" << endl;
        cout << "Print table (4)" << endl;
        cout << "Rehash (5)" << endl;
        cout << "Exit (0)" << endl;

        cin >> choise;
        string ch_name;
        string prog_name;
        int user_time;
        int new_size;

        switch (choise)
        {
            case 1:
                cout << "Channel name: ";
                cin >> ws;
                getline(cin, ch_name);
                cout << "Program name: ";
                getline(cin, prog_name);
                cout << "Time: ";
                cin >> user_time;
                insert(ch_name, prog_name, user_time);
                break;
            case 2:
                cout << "Channel name: ";
                cin >> ws;
                getline(cin, ch_name);
                cout << "New program name: ";
                getline(cin, prog_name);
                cout << "New time: ";
                cin >> user_time;
                edit_elem(ch_name, prog_name, user_time);
                break;
            case 3:
                cout << "Channel name: ";
                cin >> ws;
                getline(cin, ch_name);
                del_elem(ch_name);
                break;
            case 4:
                print_table();
                break;
            case 5:
                cout << "New bucket count: ";
                cin >> new_size;
                rehash(new_size);
                break;
            case 0:
                break;
            default:
                cout << "Invalid choise" << endl;
        }
    } while (choise != 0);

    return 0;
}