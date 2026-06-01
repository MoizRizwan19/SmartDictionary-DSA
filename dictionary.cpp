#include <iostream>
#include <unordered_map>
#include <fstream>
#include <string>

using namespace std;

// =========================
// NODE CLASS
// =========================

class Node
{
public:

    unordered_map<char, Node*> children;

    bool isEnd;

    string meaning;

    Node()
    {
        isEnd = false;
        meaning = "";
    }
};


// =========================
// TRIE CLASS
// =========================

class Trie
{
private:

    Node* root;

public:

    Trie()
    {
        root = new Node();

        loadFromFile();
    }

    // =========================
    // INSERT WORD
    // =========================

    void insert(string word, string meaning)
    {
        Node* current = root;

        for(char ch : word)
        {
            if(current->children.find(ch) == current->children.end())
            {
                current->children[ch] = new Node();
            }

            current = current->children[ch];
        }

        current->isEnd = true;

        current->meaning = meaning;

        saveToFile(word, meaning);

        cout << "Word Added Successfully";
    }

    // =========================
    // SEARCH WORD
    // =========================

    void search(string word)
    {
        Node* current = root;

        for(char ch : word)
        {
            if(current->children.find(ch) == current->children.end())
            {
                cout << "Word Not Found";
                return;
            }

            current = current->children[ch];
        }

        if(current->isEnd)
        {
            cout << word << " -> " << current->meaning;

            saveHistory(word);
        }

        else
        {
            cout << "Word Not Found";
        }
    }

    // =========================
    // DELETE WORD
    // =========================

    void deleteWord(string word)
    {
        Node* current = root;

        for(char ch : word)
        {
            if(current->children.find(ch) == current->children.end())
            {
                cout << "Word Not Found";
                return;
            }

            current = current->children[ch];
        }

        if(current->isEnd)
        {
            current->isEnd = false;

            current->meaning = "";

            cout << "Word Deleted Successfully";
        }

        else
        {
            cout << "Word Not Found";
        }
    }

    // =========================
    // DFS FOR SUGGESTIONS
    // =========================

    void dfsSuggestions(Node* node, string word)
    {
        if(node->isEnd)
        {
            cout << word << endl;
        }

        for(auto child : node->children)
        {
            dfsSuggestions(
                child.second,
                word + child.first
            );
        }
    }

    // =========================
    // SUGGEST WORDS
    // =========================

    void suggest(string prefix)
    {
        Node* current = root;

        for(char ch : prefix)
        {
            if(current->children.find(ch) == current->children.end())
            {
                cout << "No Suggestions Found";
                return;
            }

            current = current->children[ch];
        }

        dfsSuggestions(current, prefix);
    }

    // =========================
    // DISPLAY ALL WORDS
    // =========================

    void dfsAllWords(Node* node, string word)
    {
        if(node->isEnd)
        {
            cout << word
                 << " -> "
                 << node->meaning
                 << endl;
        }

        for(auto child : node->children)
        {
            dfsAllWords(
                child.second,
                word + child.first
            );
        }
    }

    void showAllWords()
    {
        dfsAllWords(root, "");
    }

    // =========================
    // COUNT WORDS
    // =========================

    int countWords(Node* node)
    {
        int count = 0;

        if(node->isEnd)
        {
            count++;
        }

        for(auto child : node->children)
        {
            count += countWords(child.second);
        }

        return count;
    }

    void totalWords()
    {
        cout << countWords(root);
    }

    // =========================
    // SAVE WORDS TO FILE
    // =========================

    void saveToFile(string word, string meaning)
    {
        ofstream file(
            "dictionary_data.txt",
            ios::app
        );

        file << word
             << ":"
             << meaning
             << endl;

        file.close();
    }

    // =========================
    // LOAD WORDS FROM FILE
    // =========================

    void loadFromFile()
    {
        ifstream file("dictionary_data.txt");

        string line;

        while(getline(file, line))
        {
            int pos = line.find(":");

            if(pos != string::npos)
            {
                string word = line.substr(0, pos);

                string meaning = line.substr(pos + 1);

                Node* current = root;

                for(char ch : word)
                {
                    if(current->children.find(ch) == current->children.end())
                    {
                        current->children[ch] = new Node();
                    }

                    current = current->children[ch];
                }

                current->isEnd = true;

                current->meaning = meaning;
            }
        }

        file.close();
    }

    // =========================
    // SAVE SEARCH HISTORY
    // =========================

    void saveHistory(string word)
    {
        ofstream file(
            "history.txt",
            ios::app
        );

        file << word << endl;

        file.close();
    }
};


// =========================
// MAIN FUNCTION
// =========================

int main(int argc, char* argv[])
{
    Trie dictionary;

    if(argc < 2)
    {
        cout << "Invalid Command";
        return 0;
    }

    string command = argv[1];

    // =========================
    // SEARCH
    // =========================

    if(command == "search")
    {
        if(argc < 3)
        {
            cout << "Enter Word";
            return 0;
        }

        dictionary.search(argv[2]);
    }

    // =========================
    // ADD
    // =========================

    else if(command == "add")
    {
        if(argc < 4)
        {
            cout << "Enter Word and Meaning";
            return 0;
        }

        dictionary.insert(
            argv[2],
            argv[3]
        );
    }

    // =========================
    // DELETE
    // =========================

    else if(command == "delete")
    {
        if(argc < 3)
        {
            cout << "Enter Word";
            return 0;
        }

        dictionary.deleteWord(argv[2]);
    }

    // =========================
    // SUGGEST
    // =========================

    else if(command == "suggest")
    {
        if(argc < 3)
        {
            cout << "Enter Prefix";
            return 0;
        }

        dictionary.suggest(argv[2]);
    }

    // =========================
    // SHOW ALL WORDS
    // =========================

    else if(command == "all")
    {
        dictionary.showAllWords();
    }

    // =========================
    // COUNT TOTAL WORDS
    // =========================

    else if(command == "count")
    {
        dictionary.totalWords();
    }

    // =========================
    // INVALID COMMAND
    // =========================

    else
    {
        cout << "Invalid Command";
    }

    return 0;
}