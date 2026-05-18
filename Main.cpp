#include "Qr.h"
#include <iostream>
#include <string>
#include <cctype>
#include <fstream>
using namespace std;

void print(){ //Print function that gives user two options, one for encoding and decoding.
    cout << "Qr generator!" << endl << endl;
    cout << "Choose one of the following options: " << endl;
    cout << "1. Encode a message into a QR code." << endl;
    cout << "2. Decode a message from a QR code." << endl;
    cout << "Enter the number corresponding to your choice." << endl << endl;
}

string getUserMessage() { //Gets user message.
    string message;
    cout << "Enter your message: " << endl;
    getline(cin, message);
    return message;
}

void saveFile(string result){ //Used https://www.youtube.com/watch?v=Rfe2Jb2JP-Y as reference and zybooks.
    int option;

    cout << "Save QR to a file?" << endl;
    cout << "1. Yes" << endl;
    cout << "2. No" << endl;
    cin >> option;
    cin.ignore();

    if(option == 1){
        string fname;
        
        cout << "Enter name for file: ";
        getline(cin, fname);

        ofstream outFile(fname);

         if (outFile.is_open()) {
            outFile << result;
            outFile.close();
            cout << "Saved to " << fname << endl;
        }
        else {
            cout << "File could not be opened.\n";
        }
    }
}

string getQr() { 
    string line;
    string fullText = "";
    cout << "Paste the QR output. Type 'Done' when done: ";
    while (true) {
        getline(cin, line);
        if (line == "Done") {
            break;
        }
        fullText += line + "\n";
    }
    return fullText;
}

void encodeMessage(){ //encoding function, gets the message, encodes it and saves it.
    string message = getUserMessage();
    QrCode Code(message);
    Code.encode();

    string result = Code.createGrid();

    cout << "The initial checksum: " << Code.getChecksum() << endl;
    cout << result;

    saveFile(result);
}

void decodeMode() {
    string qrText = getQr();
    QrCode qr;

    string decoded = qr.decode(qrText);
    cout << "Decoded message: " << decoded << endl;
}

int main(){ //A while statement that only takes 1 or 2, anything else is outputted as invalid.
    int option = 0;

    while(option != 1 && option != 2) {
        print();
        cin >> option;
        cin.ignore(); 
        if (option == 1){
            encodeMessage();
        } else if (option ==2){
            decodeMode();
        } else {
            cout << "Invalid option. Please enter 1 or 2." << endl;
        }
    }
}