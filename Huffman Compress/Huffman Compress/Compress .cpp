#include <iostream>
#include <string>
using namespace std;

string codeTable[256];

class Cnode {
public:
    int freq;
    char data;
    Cnode* pnext;
    Cnode* left;
    Cnode* right;
    Cnode() {
        pnext = NULL;
        left = NULL;
        right = NULL;
        freq = 1;
        data = '\0';
    }
};



class NRO_list {
public:
    Cnode* ph;
    Cnode* pt;
    NRO_list() { ph = NULL; pt = NULL; }
    void NRattach(Cnode* g) {
        if (ph == NULL) {
            ph = g;
            pt = g;
        }
        else {
            Cnode* ptr = ph;
            int flag = 0, flag2 = 0;
            for (; ptr != NULL; ptr = ptr->pnext) {
                if (g->data == ptr->data && g->data != '\0') {
                    flag = 1;
                    break;
                }
            }
            if (flag == 0) {
                Cnode* curr = ph; Cnode* prev = ph;
                for (int i = 0; curr != NULL; ++i) {
                    if (g->freq < curr->freq) {
                        if (curr == ph) {
                            g->pnext = ph;
                            ph = g;
                            flag2 = 1;
                            break;
                        }
                        else {
                            prev->pnext = g;
                            g->pnext = curr;
                            flag2 = 1;
                            break;
                        }
                    }
                    if ((curr == pt) && (flag2 == 0)) {
                        pt->pnext = g;
                        pt = g;
                        break;
                    }
                    if (i > 0) { prev = prev->pnext; curr = curr->pnext; }
                    else { curr = curr->pnext; }
                }
            }
        }
    }
    void disp() {
        cout << "\n========================\n\n";
        Cnode* pnn = ph;
        while (pnn != NULL) {
            cout << pnn->data << ", ";
            pnn = pnn->pnext;
            delete ph;
            ph = pnn;
        }
        cout << '\n';
    }
};

void calc_F(string s, NRO_list& cl) {
    for (int i = 0; i < s.length(); i++) {
        Cnode* pnn = new Cnode;
        pnn->data = s[i];
        for (int k = i + 1; k < s.length(); k++) {
            if (s[k] == s[i]) pnn->freq++;
        }
        cl.NRattach(pnn);
    }
}

void extract_n(NRO_list& l) {
    if (l.ph == NULL || l.ph->pnext == NULL) return;
    Cnode* first = l.ph;
    Cnode* second = l.ph->pnext;
    l.ph = second->pnext;
    first->pnext = NULL;
    second->pnext = NULL;
    Cnode* pnn = new Cnode();
    pnn->freq = first->freq + second->freq;
    pnn->data = '\0';
    pnn->left = first;
    pnn->right = second;
    l.NRattach(pnn);
}

void get_codes(Cnode* root, string code) {
    if (root == NULL) return;
    if (root->data != '\0') {
        codeTable[root->data] = code;
    }
    get_codes(root->left, code + "0");
    get_codes(root->right, code + "1");
}
string encrypt_message(string original) {
    string encrypted = "";
    for (int i = 0; i < original.length(); i++) {
        encrypted += codeTable[original[i]];
    }
    return encrypted;
}
void disp_list(NRO_list cl) {
    Cnode* ptrv = cl.ph;
    while (ptrv != NULL) {
        cout << ptrv->data << " -> " << ptrv->freq << endl;
        ptrv = ptrv->pnext;
    }
}

string ToASCII(const string& binary) {
    string res = "";
    for (int i = 0; i < binary.length(); i += 8) {
        int bitVal = 0, bitscount = 0;
        for (int j = 0; j < 8 && (i + j) < binary.length(); j++) {
            bitVal <<= 1;
            if (binary[i + j] == '1') { bitVal |= 1; bitscount++; }
        }
        res += (char)bitVal;
    }
    return res;
}

int main() {
    NRO_list cl;
    
    int nl;
    cout << "Number of letters U have used (if ur msg is ""hello"" then the # of letters = 4 (h,el,o)\n";
    cin >> nl;

    cout << "Enter the Freq list (letter1 freq1 letter2 freq2...):\n";
    for (int i = 0; i < nl; i++) {
        Cnode* pnn = new Cnode();
        
        char x;
        cin >>x;
        pnn->data = x;
        cin >> pnn->freq;
        cl.NRattach(pnn);
    }
    disp_list(cl);
    while (cl.ph->pnext != NULL) extract_n(cl);
    Cnode* root = cl.ph;
    get_codes(root, "");
    string bits;
    cout << "Enter the Binary string:\n";
    cin >> bits;
    string ascii = ToASCII(bits);
	cout << "Number of bits: " << bits.length() << endl;
    cout << "\nASCII Representation (Compressed string):\n" << ascii<<endl;

}