//단어단위로 변환(토크나이즈) 벡터화
//숙제. TF벡터를를 TF-IDF벡터로 확장
// 문서내 특정단어횟수/총단어수
//많은 문서에서 나온건 덜 중요하다.
//기존 빈도에서 빈도 * 가중치 * 가중치
//보고서도 써야해???
//바이너리, 스무딩, TF어쩌구, 소문자화 전처리 질문

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <cctype>
#include <stdexcept>
using namespace std;

vector<string> tokenize(string text) {
    vector<string> words;
    string word = "";

    for (char c : text) {
        if (c == ' ' || c == '\n' || c == '\t') {
            if (word != "") {
                words.push_back(word);
                word = "";
            }
        }
        else {
            word += c;
        }
    }

    if (word != "")
        words.push_back(word);

    return words;
}

void downchar(string& text) {//소문자 전처리 기능
        for (char& c : text) {
            c = tolower(c);
        }
    }


    // Document 클래스
class Document {
public:
    string filename;
    vector<string> words;
    vector<double> tfVector;
    double similarity;

    Document(string filename) {
        this->filename = filename;
        similarity = 0.0;
    }

    //소문자 전처리 기능을 넣은 load 함수임
    void load(const string& loadType) {
        ifstream file(filename);

        if (!file)
            throw runtime_error("파일을 열 수 없습니다: " + filename);

        string text = "";
        string line;

        while (getline(file, line))
            text += line + " ";

        if (loadType == "Y" || loadType == "y"){
            downchar(text);
        }

        words = tokenize(text);
        file.close();
    }
};

int findWord(const vector<string>& vocabulary, string word) {
    for (int i = 0; i < vocabulary.size(); i++) {
        if (vocabulary[i] == word)
            return i;
    }
    return -1;
}

vector<string> buildVocabulary(const vector<Document>& documents) {
    vector<string> vocabulary;

    for (const Document& doc : documents) {
        for (string word : doc.words) {
            if (findWord(vocabulary, word) == -1)
                vocabulary.push_back(word);
        }
    }

    return vocabulary;
}

// TF 벡터를 만드는 함수, 중첩 if문을 벡터 유형을 지정하고, 오류가 나면 에러도 일으키게 해놓았다.
vector<double> makeTFVector(const vector<string>& words, const vector<string>& vocabulary, const string& vectorType = "TFvector") {
    vector<double> tf(vocabulary.size(), 0.0);

    if (vectorType == "TFvector") {
            for (string word : words) {
                int index = findWord(vocabulary, word);
                if (index != -1)
                    tf[index]++;
            }
        }
        
    else if (vectorType == "Bvector") {
            for (string word : words) {
                int index = findWord(vocabulary, word);
                if (index != -1)
                    tf[index] = 1;
            }
        }

    else if (vectorType == "STFvector" || vectorType == "TFIDFvector") {
            for (string word : words) {
                int index = findWord(vocabulary, word);
                if (index != -1){
                    tf[index]++;
                }
            }
            for (double& value : tf) {
                value /= words.size();
            }
        }
    else{
        throw invalid_argument("벡터 지정 오류");
    }    
    return tf;
}



//

double cosineSimilarity(const vector<double>& a, const vector<double>& b) {
    double dot = 0.0;
    double normA = 0.0;
    double normB = 0.0;

    for (int i = 0; i < a.size(); i++) {
        dot += a[i] * b[i];
        normA += a[i] * a[i];
        normB += b[i] * b[i];
    }

    if (normA == 0 || normB == 0)
        return 0.0;

    return dot / (sqrt(normA) * sqrt(normB));
}

void printVector(const vector<double>& v) {
    cout << "[ ";

    for (double value : v)
        cout << value << " ";

    cout << "]" << endl;
}



int main() {
    try {
        vector<Document> documents;
        
        

        documents.push_back(Document("doc1.txt"));
        documents.push_back(Document("doc2.txt"));
        documents.push_back(Document("doc3.txt"));
        documents.push_back(Document("doc4.txt"));
        

        string loadType;
        cout << "소문자로 전처리 할것인가? Y/N :";
        cin >> loadType;

        for (Document& doc : documents)
            doc.load(loadType);
        vector<string> vocabulary = buildVocabulary(documents);

        cout << "Vocabulary" << endl;
        cout << "[ ";

        for (string word : vocabulary)
            cout << word << " ";
        cout << "]" << endl;

        string vectorType;
        cout << "무슨 벡터를 선택할것인가? STFvector Bvector STFvector TFIDFvector 중 하나를 입력하라 :";
        cin >> vectorType;

        for (Document& doc : documents){
            doc.tfVector = makeTFVector(doc.words, vocabulary, vectorType);
        }

        // TF-IDF 벡터를 계산하는 부분
        if (vectorType == "TFIDFvector") {
            vector<double> idf(vocabulary.size());

            for (int i = 0; i < vocabulary.size(); i++) {
                int docCount = 0;
                for (const Document& doc : documents) {
                    if (doc.tfVector[i] > 0)
                        docCount++;
                }
                    idf[i] = log((double)documents.size() / docCount);
            }

            for (Document& doc : documents) {
                for (int i = 0; i < doc.tfVector.size(); i++) {
                    doc.tfVector[i] *= idf[i];
                }
            }
        }



        cout << endl;
        cout << "Document TF Vectors" << endl;

        for (Document& doc : documents) {
            cout << doc.filename << " ";
            printVector(doc.tfVector);
        }

        cout << endl;
        cout << "검색어를 입력하세요: ";
        cin.ignore();// 이전한글자(\n)을 무시한다.
        string query;
        getline(cin, query);
        
        if (loadType == "Y" || loadType == "y"){
            downchar(query);
        }

        vector<string> queryWords = tokenize(query);

        vector<double> queryVector = makeTFVector(queryWords, vocabulary);

        cout << "Query TF Vector ";
        printVector(queryVector);

        cout << endl;
        cout << "Search Result" << endl;

        for (Document& doc : documents) {
            doc.similarity = cosineSimilarity(queryVector, doc.tfVector);

            cout << doc.filename << " : " << doc.similarity << endl;
        }

        int bestIndex = 0;

        for (int i = 1; i < documents.size(); i++) {
            if (documents[i].similarity >
                documents[bestIndex].similarity)
                bestIndex = i;
        }

        cout << endl;
        cout << "가장 유사한 문서: " << documents[bestIndex].filename << endl;
        cout << "유사도: " << documents[bestIndex].similarity << endl;
    }
    catch (const exception& e) {
        cerr << "오류: " << e.what() << endl;
        return 1;
    }

    return 0;
}