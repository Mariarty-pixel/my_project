#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <cstring>

using namespace std;

const string DEFAULT_FILENAME = "data.xml";


map<string, int> readXML(const string& filename) {
    map<string, int> data;
    ifstream file(filename);

    if (!file.is_open()) {
        return data;
    }

    string line;
    string currentKey;
    int currentValue;

    while (getline(file, line)) {
       
        size_t startPos = line.find("<item>");
        if (startPos != string::npos) {
           
            size_t keyStart = line.find("<key>", startPos);
            if (keyStart != string::npos) {
                keyStart += 5; 
                size_t keyEnd = line.find("</key>", keyStart);
                if (keyEnd != string::npos) {
                    currentKey = line.substr(keyStart, keyEnd - keyStart);

                 
                    size_t valueStart = line.find("<value>", keyEnd);
                    if (valueStart != string::npos) {
                        valueStart += 7; 
                        size_t valueEnd = line.find("</value>", valueStart);
                        if (valueEnd != string::npos) {
                            string valueStr = line.substr(valueStart, valueEnd - valueStart);
                            try {
                                currentValue = stoi(valueStr);
                                data[currentKey] = currentValue;
                            }
                            catch (...) {
                               
                            }
                        }
                    }
                }
            }
        }
    }

    file.close();
    return data;
}


void writeXML(const string& filename, const map<string, int>& data) {
    ofstream file(filename);

    if (!file.is_open()) {
        cerr << "Error: Cannot create file " << filename << endl;
        return;
    }

    file << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>" << endl;
    file << "<data>" << endl;

    for (const auto& pair : data) {
        file << "    <item>" << endl;
        file << "        <key>" << pair.first << "</key>" << endl;
        file << "        <value>" << pair.second << "</value>" << endl;
        file << "    </item>" << endl;
    }

    file << "</data>" << endl;
    file.close();
}

int main(int argc, char* argv[]) {
    string filename;


    if (argc > 1) {
        filename = argv[1];
    }
    else {
        filename = DEFAULT_FILENAME;
    }


    map<string, int> data = readXML(filename);


    string name;
    int value;

    while (cin >> name >> value) {
        data[name] = value;
    }
    writeXML(filename, data);

    return 0;
}
