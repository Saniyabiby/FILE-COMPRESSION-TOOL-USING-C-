// main.cpp
#include <bits/stdc++.h>
using namespace std;

struct Node {
    char ch;
    int freq;
    Node *left, *right;
    Node(char c, int f) : ch(c), freq(f), left(NULL), right(NULL) {}
};

struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};

unordered_map<char, string> huffmanCode;
unordered_map<string, char> reverseCode;

void buildCode(Node* root, string str) {
    if (!root) return;
    if (!root->left && !root->right) {
        huffmanCode[root->ch] = str;
        reverseCode[str] = root->ch;
    }
    buildCode(root->left, str + "0");
    buildCode(root->right, str + "1");
}

Node* buildHuffmanTree(unordered_map<char,int>& freq) {
    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (auto& pair : freq) pq.push(new Node(pair.first, pair.second));

    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        Node* merged = new Node('\0', left->freq + right->freq);
        merged->left = left;
        merged->right = right;
        pq.push(merged);
    }
    return pq.top();
}

string encode(string text) {
    unordered_map<char,int> freq;
    for (char c : text) freq[c]++;
    Node* root = buildHuffmanTree(freq);
    buildCode(root, "");

    string encoded = "";
    for (char c : text) encoded += huffmanCode[c];
    return encoded;
}

string decode(string encoded) {
    string decoded = "", temp = "";
    for (char bit : encoded) {
        temp += bit;
        if (reverseCode.find(temp) != reverseCode.end()) {
            decoded += reverseCode[temp];
            temp = "";
        }
    }
    return decoded;
}

int main() {
    // Input file
    ifstream inFile("input.txt");
    stringstream buffer;
    buffer << inFile.rdbuf();
    string text = buffer.str();
    inFile.close();

    cout << "Original Text: " << text << endl;

    // Compress
    string encoded = encode(text);
    ofstream outFile("compressed.bin");
    outFile << encoded;
    outFile.close();

    cout << "Encoded (compressed) data written to compressed.bin" << endl;

    // Decompress
    ifstream compFile("compressed.bin");
    string encodedData;
    compFile >> encodedData;
    compFile.close();

    string decoded = decode(encodedData);
    ofstream decFile("decompressed.txt");
    decFile << decoded;
    decFile.close();

    cout << "Decompressed text written to decompressed.txt" << endl;
    return 0;
}
