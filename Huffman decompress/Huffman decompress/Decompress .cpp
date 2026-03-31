#include<iostream>
#include <string>
using namespace std;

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
				Cnode* ptr = ph; Cnode* prev = ph;
				for (int i = 0; ptr != NULL; ++i) {
					if (g->freq < ptr->freq) {
						if (ptr == ph) {
							g->pnext = ph;
							ph = g;
							flag2 = 1;
							break;
						}
						else {
							prev->pnext = g;
							g->pnext = ptr;
							flag2 = 1;
							break;
						}
					}
					if ((ptr == pt) && (flag2 == 0)) {
						pt->pnext = g;
						pt = g;
						break;
					}
					if (i > 0) { prev = prev->pnext; ptr = ptr->pnext; }
					else { ptr = ptr->pnext; }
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


string ToBinary(string ascii, int length) {
	string res = "";
	int bitCount = 0;
	for (int i = 0; i < ascii.length(); i++) {
		char c = ascii[i];
		for (int j = 7; j >= 0; j--) {
			if (bitCount == length) return res;
			if (c & (1 << j)) res += "1";
			else res += "0";
			bitCount++;
		}
	}
	return res;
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


string decrypt_message(string encrypted, Cnode* root, int bitlength) {
	string decrypted = "";
	Cnode* current = root;
	for (int i = 0; i < bitlength; ++i) {
		if (encrypted[i] == '0') current = current->left;
		else current = current->right;
		if (current->left == NULL && current->right == NULL) {
			decrypted += current->data;
			current = root;
		}
	}
	return decrypted;
}

int main() {
	NRO_list cl;
	int nl;
	cout << "Number of letters U have used\n";
	cin >> nl;
	string x;
	cout << "Enter the Freq list (letter1 freq1 letter2 freq2...):\n";
		
	for (int i = 0; i < nl; i++) {
		Cnode* pnn = new Cnode();
		char x;
		cin >> x;
		pnn->data = x;
		cin >> pnn->freq;
		cl.NRattach(pnn);
	}
	while (cl.ph->pnext != NULL) extract_n(cl);

	Cnode* root = cl.ph;
	cout << "Huffman Decompression Module" << endl;
	string ascii;
	cout << "Enter the ASCII string to decompress: ";
	cin >> ascii;
	int nb;
	cout << "Enter the number of bits in original binary string: \n";
	cin >> nb;
	string binary = ToBinary(ascii,nb);
	cout << "Binary representation: " << binary << endl;
	string Original= decrypt_message(binary, root, binary.length());
	cout << "Decompressed Original Message: " << Original << endl;
}