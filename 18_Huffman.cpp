#include <bits/stdc++.h>
using namespace std;

struct Hnode {
    char data;
    int freq;
    Hnode *left, *right;

    Hnode(char d, int f) {
        data = d;
        freq = f;
        left = right = nullptr;
    }
};

struct PriorityQueue {
    int size;
    int capacity;
    vector<Hnode*> array;

    PriorityQueue(int cap = 100) {
        size = 0;
        capacity = cap;
        array.resize(capacity);
    }
};

void calculate_freq(string sent, vector<char>& ch, vector<int>& freq, int &unique_count) {
    for (char c : sent) 
    {
        if (c == '\n') continue;

        int j;
        for (j = 0; j < unique_count; j++) {
            if (ch[j] == c) {
                freq[j]++;
                break;
            }
        }

        if (j == unique_count) {
            ch.push_back(c);
            freq.push_back(1);
            unique_count++;
        }
    }
}

PriorityQueue* createPriorityQueue(int size) {
    return new PriorityQueue(size);
}

void insertPriorityQueue(PriorityQueue* pq, Hnode* node) {
    if (pq->size == pq->capacity)
        return;

    int i = pq->size;
    pq->array[i] = node;
    pq->size++;

    while (i > 0) {
        if (pq->array[i - 1]->freq > pq->array[i]->freq) {
            swap(pq->array[i], pq->array[i - 1]);
        }
        i--;
    }

    // DEBUG PRINT
    cout << "         pq : ";
    for (int k = 0; k < pq->size; k++)
        cout << pq->array[k]->data << " ,";
    cout << "\n";
}

Hnode* extractMin(PriorityQueue* pq) {
    Hnode* ret = pq->array[0];
    for (int i = 1; i < pq->size; i++)
        pq->array[i - 1] = pq->array[i];
    pq->size--;
    return ret;
}

Hnode* Build_huffman_tree(vector<char>& ch, vector<int>& freq, int size) {
    cout << "Entered build tree\n";
    PriorityQueue* pq = createPriorityQueue(size);
    cout << " created pq\n";
    cout << "      entered loop\n";

    for (int i = 0; i < size; i++) {
        Hnode* p = new Hnode(ch[i], freq[i]);
        insertPriorityQueue(pq, p);
        cout << "            inserted " << ch[i] << "\n";
    }

    while (pq->size > 1) {
        Hnode* left = extractMin(pq);
        cout << "         left = " << left->data << "\n";

        Hnode* right = extractMin(pq);
        cout << "         right = " << right->data << "\n";

        Hnode* newNode = new Hnode('$', left->freq + right->freq);
        newNode->left = left;
        newNode->right = right;

        insertPriorityQueue(pq, newNode);
    }

    return extractMin(pq);
}

string codesChar[100];
int count3 = -1;

void printHCodes(Hnode* root, int arr[], int top) {
    if (root->left) {
        arr[top] = 0;
        printHCodes(root->left, arr, top + 1);
    }

    if (root->right) {
        arr[top] = 1;
        printHCodes(root->right, arr, top + 1);
    }

    if (!root->left && !root->right) {
        cout << root->data << " : ";
        count3++;
        codesChar[count3].push_back(root->data);

        for (int i = 0; i < top; i++) {
            cout << arr[i];
            codesChar[count3].push_back(arr[i] ? '1' : '0');
        }
        cout << "\n";
    }
}

void HuffCodes(Hnode* root) {
    int arr[100], top = 0;
    cout << "\nHuffman Codes:\n";
    printHCodes(root, arr, top);
}

int main() {
    string sent = "hello world";
    // cout << "Enter SMS text: ";
    // getline(cin, sent);

    vector<char> ch;
    vector<int> freq;
    int unique_count = 0;

    calculate_freq(sent, ch, freq, unique_count);

    Hnode* root = Build_huffman_tree(ch, freq, unique_count);

    cout << root->freq << "\n";

    HuffCodes(root);

    // -----------------------
    // Build encoded string
    // -----------------------
    string encoded = "";
    for (char c : sent) {
        for (int j = 0; j <= count3; j++) {
            if (c == codesChar[j][0]) {
                for (int k = 1; k < codesChar[j].size(); k++) {
                    encoded.push_back(codesChar[j][k]);
                }
            }
        }
    }

    // -----------------------
    // Decode encoded string
    // -----------------------
    string decoded = "";
    Hnode* cur = root;

    for (char bit : encoded) {
        if (bit == '0') cur = cur->left;
        else cur = cur->right;

        if (!cur->left && !cur->right) {
            decoded.push_back(cur->data);
            cur = root;
        }
    }

    // -----------------------
    // FINAL CLEAN OUTPUT
    // -----------------------
    cout << "\nEncoded : " << encoded << "\n";
    cout << "Decoded : " << decoded << "\n";

    return 0;
}
