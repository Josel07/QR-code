#include <string>
using namespace std;

class QrCode {
    public:
        QrCode(string mss = "");

        void setMessage (string mss);
        string getMessage() const;
        string getBinary() const;
        int getChecksum() const;

        int cChecksum(string text);
        string textToBinary(string text);
        string binaryToText(string binary);

        void encode();
        string createGrid();
        string constructGrid(string binary, int checksum);

        string decode(string qrText);


    private:
        string message;
        string binaryText;
        int checksum;
};
