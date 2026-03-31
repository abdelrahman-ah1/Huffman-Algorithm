#include <iostream>
#include <string>
#include <fstream>

using namespace std;

string codeTable[256];

class Cnode {
public:
    int freq;
    unsigned char data;
    Cnode* pnext, * left, * right;

    Cnode(unsigned char d = '\0', int f = 0) {
        data = d;
        freq = f;
        pnext = left = right = NULL;
    }
};


class NRO_list {
public:
    Cnode* ph;
    NRO_list() : ph(NULL) {}

    void NRattach(Cnode* g) {
        if (!ph || g->freq < ph->freq) {
            g->pnext = ph;
            ph = g;
        }
        else {
            Cnode* curr = ph;
            while (curr->pnext && curr->pnext->freq <= g->freq) {
                curr = curr->pnext;
            }
            g->pnext = curr->pnext;
            curr->pnext = g;
        }
    }
};

void get_codes(Cnode* root, string code) {
    if (!root) return;
    if (!root->left && !root->right) {
        codeTable[root->data] = code;
        return;
    }
    get_codes(root->left, code + "0");
    get_codes(root->right, code + "1");
}


string compress(string data, int& totalBits) {
    string packed = "";
    char bu = 0;
    int bitCount = 0;
    totalBits = 0;

    for (int i = 0; i < data.length(); i++) {
        string code = codeTable[(unsigned char)data[i]];

        for (int j = 0; j < code.length(); j++) {
            bu <<= 1;
            if (code[j] == '1') {
                bu |= 1;
            }
            bitCount++;
            totalBits++;

            if (bitCount == 8) {
                packed += (char)bu;
                bu = 0;
                bitCount = 0;
            }
        }
    }
    if (bitCount > 0) {
        bu <<= (8 - bitCount);
        packed += (char)bu;
    }

    return packed;
}

string decompress(string packed, Cnode* root, int totalBits) {
    string decrypted = "";
    Cnode* curr = root;
    int bitsProcessed = 0;

    for (int i = 0; i < packed.length(); i++) {
        unsigned char byte = (unsigned char)packed[i];

        for (int bitPos = 7; bitPos >= 0; bitPos--) {
            if (bitsProcessed >= totalBits) break;

            if (byte & (1 << bitPos)) {
                curr = curr->right;
            }
            else {
                curr = curr->left;
            }

            if (!curr->left && !curr->right) {
                decrypted += curr->data;
                curr = root;
            }
            bitsProcessed++;
        }
    }
    return decrypted;
}




void build(NRO_list& cl) {
    while (cl.ph && cl.ph->pnext) {
        Cnode* first = cl.ph;
        Cnode* second = cl.ph->pnext;
        cl.ph = second->pnext;

        Cnode* parent = new Cnode('\0', first->freq + second->freq);
        parent->left = first;
        parent->right = second;
        cl.NRattach(parent);
    }
}

void clear_tree(Cnode* root) {
    if (!root) return;
    clear_tree(root->left);
    clear_tree(root->right);
    delete root;
}

int main() {
    
    cout << "Do you want to compress or decompress a file? (enter 'c' for compressing or 'd' for decompress\n";
    char in;
    cin >> in;
    if (in == 'c') {
        string s;
        string fileContent = "";
        string ascii;
        Cnode* root = NULL;



        int bitlen = 0;
        cout << "Enter your file name with its extention (sample.bmp) :\n";
        cin >> s;
        ifstream read(s, ifstream::binary);
        if (!read) {
            cout << "Error: Could not open " << s << endl;
            return 1;
        }

        
        char ch;

        read.seekg(0, read.end);
        int ct = read.tellg();

        read.seekg(0, read.beg);

        while (ct--) {
            read.read(&ch, 1);
            fileContent += ch;
        }
        read.close();

        int freqArr[256] = { 0 };

        NRO_list cl;

        //freq
        for (int i = 0; i < fileContent.length(); i++) {
            freqArr[(unsigned char)fileContent[i]]++;
        }

        for (int i = 0; i < 256; i++) {
            if (freqArr[i] > 0) {
                cl.NRattach(new Cnode((unsigned char)i, freqArr[i]));
            }
        }
        

        //Build Huffman Tree
        build(cl);
        root = cl.ph;
        get_codes(root, "");

        //compress
        bitlen = 0;
        ascii = compress(fileContent, bitlen);
        ofstream compressed("Compressed.txt", ofstream::binary);
        for (int i = 0; i < ascii.length(); i++) {
            char c = ascii[i];
            compressed.write(&c, 1);
        }
        compressed.close();

        ofstream extention("extention.txt", ofstream::binary);
        string exten = "restored";
        int i=0;
        for ( i= s.length(); s[i] != '.'; i--) {

            
        }
        for (; i < s.length(); ++i) { exten += s[i]; }
        extention << exten;
        ofstream freqFile("metadata.txt");
        for (int i = 0; i < 256; i++) {
            if (freqArr[i] > 0) {
                freqFile << i << " " << freqArr[i] << " ";
            }
        }
        freqFile << "-1";
        freqFile << " " << bitlen;
        freqFile.close();
        cout << "Original Size: " << fileContent.length() << " bytes" << endl;
        cout << "Compressed Size (packed): " << ascii.length() << " bytes" << endl;
        return 0;

    }
    else if(in=='d') {
        //decompress
        string s;
        string fileDecom;
        cout << "Enter your file name that you want to decompress with its extention (compressed.txt) without spaces :\n";
        cin >> s;
        ifstream readDecom(s, ifstream::binary);
        if (!readDecom) {
            cout << "Error: Could not open " << s << endl;
            return 1;
        }

        int freqArr[256] = { 0 };
        int charIdx, frequency, bitlen;

        ifstream metaRead("metadata.txt");
        if (!metaRead) {
            cout << "Error: metadata.txt not found!" << endl;
            return 1;
        }

        NRO_list cl;
        while (metaRead >> charIdx && charIdx != -1) {
            metaRead >> frequency;
            freqArr[charIdx] = frequency;
            cl.NRattach(new Cnode((char)charIdx, frequency));
        }
        metaRead >> bitlen; 
        metaRead.close();

        build(cl);
        Cnode* root = cl.ph;

        char ch;

        readDecom.seekg(0, readDecom.end);
        int ct = readDecom.tellg();

        readDecom.seekg(0, readDecom.beg);

        while (ct--) {
            readDecom.read(&ch, 1);
            fileDecom += ch;
        }
        readDecom.close();

        
        string restored = decompress(fileDecom, root, bitlen);
        cout << restored;
        string exten = "";
        ifstream extention("extention.txt");
        if (!extention) {
            cout << "Error: Could not open extention.txt" << endl;
            return 1;
        }


        char c;

        extention.seekg(0, extention.end);
        int ctt = extention.tellg();

        extention.seekg(0, extention.beg);

        while (ctt--) {
            extention.read(&c, 1);
            exten += c;
        }
        extention.close();

        
        ofstream restoredFile(exten, ofstream::binary);
        for (int i = 0; i < restored.length(); ++i) {
            char a = restored[i];
            restoredFile.write(&a, 1);
        }
        restoredFile.close();
        //
       
        clear_tree(root);
    }
}