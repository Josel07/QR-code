#include "Qr.h"
#include <iostream>
using namespace std;

QrCode::QrCode(string mss) { //binary text is set to have nothing initialy, and checksum is an int, so it's initial is 0.
    message = mss;
    binaryText = "";
    checksum = 0;
}

void QrCode::setMessage(string mss){
    message = mss;
}

string QrCode::getMessage() const {
    return message;
}

string QrCode::getBinary() const {
    return binaryText;
}

int binaryToDec(string binary) { 
    int dValue = 0;
    int power = 1;
    for(int i = binary.size() - 1; i >= 0; i--) {
        if (binary[i] == '1'){ //Since binary uses a base of 2, it's value is 2^n.
            dValue += power;
        }
        power *= 2;
    }
    return dValue;
}

string decToBinary(int num, int nbits) {
    string binary = "";

    for (int i = nbits - 1; i >= 0; i--) {
        int power = 1;

        for (int j = 0; j < i; j++) { 
            power *= 2;
        }

        if (num >= power) {
            binary += '1';
            num -= power;
        }
        else {
            binary += '0';
        }
    }

    return binary;
}

string charsToBinary(int num ) {
    string binary = "";
    for(int i = 7; i >=0; i--) { //i = 7, becuase of binary using 8 digits, so 0-7.
        int power = 1;
        for(int j = 0; j < i; j++) {
            power *= 2;
        }
        if (num >= power) {
            binary += '1';
            num -= power;
        } else {
            binary += '0';
        }
    }
    return binary;
}
string QrCode::textToBinary(string text) {
    string binary = "";
    for(int i = 0; i < text.size(); i++) {
        int asciiValue = static_cast<int>(text[i]); //converts each letter into its value.
        binary += charsToBinary(asciiValue);
    }

    return binary;
}

string QrCode::binaryToText(string binary) {
    string text = "";
    for (int i = 0; i + 7 < binary.size(); i += 8) { 
        string byte = "";
        for(int j = i; j < i + 8; j++) {
            byte += binary[j];
        }
        int asciiValue = binaryToDec(byte);
        text += static_cast<char>(asciiValue);
    }

    return text;
}

string csToBinary(int checksum) {
    return decToBinary(checksum, 8);
}

int QrCode::getChecksum() const {
    return checksum;
}

void QrCode::encode() {
    checksum = cChecksum(message);
    binaryText = textToBinary(message);

}

int QrCode::cChecksum(string text) {
    int sum = 0;
    for (int i = 0; i < text.size(); i++) {
        sum += static_cast<int>(text[i]);
    }
    return sum % 256; //Used ChatGPT to help understand how many bits are needed for the checksum, and since 256 is 2^8, 8 bits are needed.
}

//Creating the grid for the Qr code. Used Zybooks and Yt Video: https://www.youtube.com/watch?v=uKSHwCKJ0Es. As a refresher.
//Additional research was used, https://www.khanacademy.org/computing/computers-and-internet/xcae6f4a7ff015e7d:digital-information/xcae6f4a7ff015e7d:bits-and-bytes/a/bits-binary-digits;

string QrCode::constructGrid(string binary, int checksum) {
    string startMarker = "10101010";
    string messageSize = decToBinary(binary.size(), 16);
    string checksumBits = csToBinary(checksum);

    // Hidden signature: Jlcode.
    string signature = "010010100110110001100011011011110110010001100101";

    string fullData = startMarker + messageSize + checksumBits + binary + signature;

    // Find smallest square size
    int gridSize = 1;

    while (gridSize * gridSize < fullData.size()) {
        gridSize++;
    }

    while (fullData.size() < gridSize * gridSize) {

        fullData += "0";

    }

    string output = "";

    output += "Header: start marker + message size + checksum.\n";
    output += "Signature: Jlcode is hidden at the end of the QR data.\n";
    output += "The decoder ignores the signature because message length is stored in the header.\n\n";
    output += "QR_START\n";

    int index = 0;

    for (int row = 0; row < gridSize; row++) {

        for (int col = 0; col < gridSize; col++) {
            if (fullData[index] == '1') {
                output += "##";
            }
            else {
                output += "..";
            }
            index++;
        }
        output += "\n";
    }
    output += "QR_END\n";
    return output;
}

string QrCode::createGrid() {
    return constructGrid(binaryText, checksum);
}

string QrCode::decode(string gridText) {
    string allBits = "";

    for (int i = 0; i + 1 < gridText.size(); i++) {
        if (gridText[i] == '#' && gridText[i + 1] == '#') { //used # and . characters, any other character could've been used.
            allBits += "1";
            i++;
        }
        else if (gridText[i] == '.' && gridText[i + 1] == '.') {
            allBits += "0";
            i++;
        }
    }
    if (allBits.size() < 32) {
        return "";
    }

    string startMarker = "";

    for (int i = 0; i < 8; i++) {
        startMarker += allBits[i];
    }
    if (startMarker != "10101010") { //Checks for any nonequavilant checksum errors.
        cout << "Warning: start marker does not match.\n"; 
    }

    string sizeBits = "";

    for (int i = 8; i < 24; i++) { //Used Chatgpt to help with the loops, specificly the range. Did use assistance with this part.
        sizeBits += allBits[i];
    }
    int messageBitLength = binaryToDec(sizeBits);
    string checksumBits = "";

    for (int i = 24; i < 32; i++) {
        checksumBits += allBits[i];
    }
    int storedChecksum = binaryToDec(checksumBits);
    string messageBits = "";

    for (int i = 32; i < 32 + messageBitLength; i++) {
        messageBits += allBits[i];
    }
    string decodedText = binaryToText(messageBits);
    int decodedChecksum = cChecksum(decodedText);

    cout << "Stored checksum: " << storedChecksum << endl;
    cout << "Decoded checksum: " << decodedChecksum << endl;

    if (storedChecksum == decodedChecksum) {
        cout << "Checksum match: data looks safe.\n";
    }
    else {
        cout << "Checksum mismatch: data may be corrupted.\n";
    }
    return decodedText;
}
