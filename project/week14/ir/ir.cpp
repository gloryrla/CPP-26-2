#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <cctype>
#include <stdexcept>
using namespace std;

vector<string> tokenize(string text)
{
    vector<string> words;
    string word = "";

    for (char c : text)
    {
        if (c == ' ' || c == '\n' || c == '\t')
        {
            if (word != "")
            {
                words.push_back(word);
                word = "";
            }
        }
        else
        {
            word += c;
        }
    }

    if (word != "")
        words.push_back(word);

    return words;
}

// 단어를 소문자로 바꿔 반환
string toLower(string word)
{
    for (char &c : word)
        c = tolower((unsigned char)c); // 한글 같은 비ASCII 바이트는 그대로 둠

    return word;
}

// 파일 하나의 객체
class Document
{
public:
    string filename;
    vector<string> words;
    vector<double> tfVector;
    double similarity;

    Document(string filename)
    {
        this->filename = filename;
        similarity = 0.0;
    }

    void load()
    {
        ifstream file(filename);

        if (!file)
            throw runtime_error("파일을 열 수 없습니다: " + filename);

        string text = "";
        string line;

        while (getline(file, line))
            text += line + " ";

        words = tokenize(text); // 한단어씩 자른 백터
        file.close();
    }
};

// vocabulary안에 word 인덱스 반환 없으면 -1
int findWord(const vector<string> &vocabulary, string word)
{
    for (int i = 0; i < vocabulary.size(); i++)
    {
        if (vocabulary[i] == word)
            return i;
    }
    return -1;
}

// 한단어씩 자르는 word백터 중복 제거 후 vocabulary 반환
vector<string> buildVocabulary(const vector<Document> &documents)
{
    vector<string> vocabulary;

    for (const Document &doc : documents)
    {
        for (string word : doc.words)
        {
            if (findWord(vocabulary, word) == -1)
                vocabulary.push_back(word);
        }
    }

    return vocabulary;
}

vector<double> makeTFVector(const vector<string> &words, const vector<string> &vocabulary)
{
    vector<double> tf(vocabulary.size(), 0.0);

    for (string word : words)
    {
        int index = findWord(vocabulary, word);
        if (index != -1)
            tf[index]++;
    }

    return tf;
}

// 1. Binary Vector
vector<double> makeBinaryVector(const vector<string> &words, const vector<string> &vocabulary)
{
    vector<double> tf(vocabulary.size(), 0.0);

    for (string word : words)
    {
        int index = findWord(vocabulary, word);
        if (index != -1)
            tf[index] = 1; // 개수가 아닌 존재 여부만 표시
    }

    return tf;
}
// 2. smoothing TF vector
vector<double> makeSmoothingTFVector(const vector<string> &words, const vector<string> &vocabulary)
{
    vector<double> tf(vocabulary.size(), 0.0);

    for (string word : words)
    {
        int index = findWord(vocabulary, word);
        if (index != -1)
            tf[index]++;
    }

    // smoothing Tf vector = 문서 내 특정 단어 출현 횟수 / 문서 내 총 단어 수)
    for (int i = 0; i < tf.size(); i++)
    {
        tf[i] /= words.size();
    }

    return tf;
}

double cosineSimilarity(const vector<double> &a, const vector<double> &b)
{
    double dot = 0.0;
    double normA = 0.0;
    double normB = 0.0;

    for (int i = 0; i < a.size(); i++)
    {
        dot += a[i] * b[i];
        normA += a[i] * a[i];
        normB += b[i] * b[i];
    }

    if (normA == 0 || normB == 0)
        return 0.0;

    return dot / (sqrt(normA) * sqrt(normB));
}

void printVector(const vector<double> &v)
{
    cout << "[ ";

    for (double value : v)
        cout << value << " ";

    cout << "]" << endl;
}

int main()
{
    try
    {
        vector<Document> documents;
        int DocumentCnt = 4;

        // 전처리 선택
        char lower;
        bool useLower = false;
        cout << "소문자화 하시겠습니까? (y/n): ";
        cin >> lower;
        cin.ignore(); // 아래 getline이 남은 줄바꿈을 읽지 않도록 비움

        if (lower == 'y' || lower == 'Y')
            useLower = true;
        else if (lower == 'n' || lower == 'N')
            useLower = false;
        else
            throw runtime_error("y 또는 n을 입력해야 합니다");

        documents.push_back(Document("doc1.txt"));
        documents.push_back(Document("doc2.txt"));
        documents.push_back(Document("doc3.txt"));
        documents.push_back(Document("doc4.txt"));

        for (Document &doc : documents)
            doc.load();

        // 소문자화 (vocabulary를 만들기 전에 해야 A와 a가 한 단어로 합쳐짐)
        if (useLower)
        {
            for (Document &doc : documents)
            {
                for (string &word : doc.words)
                    word = toLower(word);
            }
        }

        vector<string> vocabulary = buildVocabulary(documents);

        cout << "Vocabulary" << endl;
        cout << "[ ";

        for (string word : vocabulary)
            cout << word << " ";
        cout << "]" << endl;

        // 표현 방식 선택
        int choice = 0;
        cout << endl;
        cout << "표현 방식을 선택하세요 (1: Binary, 2: TF, 3: smoothing TF, 4: TF-IDF): ";
        cin >> choice;
        cin.ignore(); // 아래 getline이 남은 줄바꿈을 읽지 않도록 비움

        if (choice == 1)
        {
            // 1.binary
            for (Document &doc : documents)
                doc.tfVector = makeBinaryVector(doc.words, vocabulary);

            cout << endl;
            cout << "Document binaryVector Vectors" << endl;

            for (Document &doc : documents)
            {
                cout << doc.filename << " ";
                printVector(doc.tfVector);
            }
        }
        else if (choice == 2)
        {
            // 0.Tf vectors
            for (Document &doc : documents)
                doc.tfVector = makeTFVector(doc.words, vocabulary);

            cout << endl;
            cout << "Document TF Vectors" << endl;

            for (Document &doc : documents)
            {
                cout << doc.filename << " ";
                printVector(doc.tfVector);
            }
        }
        else if (choice == 3)
        {
            // 2.smothingTf
            for (Document &doc : documents)
                doc.tfVector = makeSmoothingTFVector(doc.words, vocabulary);

            cout << endl;
            cout << "Document smoothingTF Vectors" << endl;

            for (Document &doc : documents)
            {
                cout << doc.filename << " ";
                printVector(doc.tfVector);
            }
        }
        else if (choice == 4)
        {
            // 3. Tf-idf vector
            for (Document &doc : documents)
                doc.tfVector = makeTFVector(doc.words, vocabulary);

            // 특정 단어가 출현한 문서의 개수
            vector<double> idf(vocabulary.size(), 0.0);

            for (int i = 0; i < vocabulary.size(); i++)
            {
                int df = 0; // 이 단어가 들어간 문서 수

                // 문서별로 voca 안에 단어 있는지 findword로 탐색
                for (const Document &doc : documents)
                {
                    if (findWord(doc.words, vocabulary[i]) != -1)
                        df++;
                }

                // log (총 문서의 개수/ 특정 단어가 출현한 문서의 개수)
                idf[i] = log((double)documents.size() / df);
            }

            for (Document &doc : documents)
            {
                for (int i = 0; i < doc.tfVector.size(); i++)
                    doc.tfVector[i] = doc.tfVector[i] * idf[i]; // TF vector * Idf
            }

            cout << endl;
            cout << "Document Tf-idf Vectors" << endl;

            for (Document &doc : documents)
            {
                cout << doc.filename << " ";
                printVector(doc.tfVector);
            }
        }
        else
        {
            throw runtime_error("1~4 중에서 선택해야 합니다");
        }

        cout << endl;
        cout << "검색어를 입력하세요: ";

        string query;
        getline(cin, query);

        vector<string> queryWords = tokenize(query);

        // 문서와 같은 전처리를 검색어에도 적용
        if (useLower)
        {
            for (string &word : queryWords)
                word = toLower(word);
        }

        if (queryWords.empty())
            throw runtime_error("검색어가 비어 있습니다");

        // 문서와 같은 방식으로 검색어를 벡터화 (TF-IDF(4)는 검색어에 IDF를 곱하지 않고 TF 사용)
        vector<double> queryVector;

        if (choice == 1)
            queryVector = makeBinaryVector(queryWords, vocabulary);
        else if (choice == 3)
            queryVector = makeSmoothingTFVector(queryWords, vocabulary);
        else
            queryVector = makeTFVector(queryWords, vocabulary);

        cout << "Query TF Vector ";
        printVector(queryVector);

        cout << endl;
        cout << "Search Result" << endl;

        for (Document &doc : documents)
        {
            doc.similarity = cosineSimilarity(queryVector, doc.tfVector);

            cout << doc.filename << " : " << doc.similarity << endl;
        }

        int bestIndex = 0;

        for (int i = 1; i < documents.size(); i++)
        {
            if (documents[i].similarity >
                documents[bestIndex].similarity)
                bestIndex = i;
        }

        cout << endl;
        cout << "가장 유사한 문서: " << documents[bestIndex].filename << endl;
        cout << "유사도: " << documents[bestIndex].similarity << endl;
    }
    catch (const exception &e)
    {
        cerr << "오류: " << e.what() << endl;
        return 1;
    }

    return 0;
}