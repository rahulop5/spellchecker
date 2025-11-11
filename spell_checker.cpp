#include <bits/stdc++.h>
using namespace std;

// to make everything lowercase to match the dictioonary
string cleanWord(const string &word)
{
    string cleaned;
    for (char c : word)
    {
        if (isalpha(c))
            cleaned += tolower(c);
    }
    return cleaned;
}

// Levenshtein Distance DP function with added transposition condition in the dp 
int editDistance(const string &s1, const string &s2)
{
    int n = s1.size(), m = s2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));

    for (int i = 0; i <= n; ++i)
    {
        dp[i][0] = i;
    }
    for (int j = 0; j <= m; ++j)
    {
        dp[0][j] = j;
    }

    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
            dp[i][j] = min({dp[i - 1][j] + 1,          // deletion
                            dp[i][j - 1] + 1,          // insertion
                            dp[i - 1][j - 1] + cost}); // substitution

            // Transposition
            if (i > 1 && j > 1 && s1[i - 1] == s2[j - 2] && s1[i - 2] == s2[j - 1]){
                dp[i][j] = min(dp[i][j], dp[i - 2][j - 2] + cost);
            }
        }
    }
    return dp[n][m];
}

// storing the entire thing in the main memory
unordered_set<string> loadDictionary(const string &filename)
{
    unordered_set<string> dict;
    ifstream file(filename);
    string word;
    while (file >> word)
    {
        dict.insert(word);
    }
    return dict;
}

//candidate generatiom
vector<pair<string, int>> generateCandidates(const string &word, const unordered_set<string> &dict)
{
    vector<pair<string, int>> candidates;
    for (const auto &w : dict)
    {
        int dist = editDistance(word, w);
        if (dist <= 2)
        { // limit to small edit distance for performance
            candidates.push_back({w, dist});
        }
    }

    // Rank by: smaller distance + higher frequency
    sort(candidates.begin(), candidates.end(), [](auto &a, auto &b)
         { return a.second < b.second; });

    if (candidates.size() > 5)
        candidates.resize(5);
    return candidates;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Loading dictionary..." << endl;
    unordered_set<string> dictionary = loadDictionary("dictionary.txt");
    cout << "Loaded " << dictionary.size() << " words.\n\n";

    string filename = "sample.txt";

    ifstream in(filename);
    if (!in.is_open())
    {
        cerr << "Error: Cannot open file " << filename << endl;
        return 1;
    }

    unordered_map<string, vector<string>> misspelledIndex; // (word -> candidates)
    vector<string> allWords;

    string word;
    while (in >> word)
    {
        string clean = cleanWord(word);
        if (clean.empty())
            continue;

        allWords.push_back(clean);
        if (dictionary.find(clean) == dictionary.end())
        {
            vector<pair<string, int>> candidates = generateCandidates(clean, dictionary);
            vector<string> top;
            for (auto &p : candidates)
                top.push_back(p.first);
            misspelledIndex[clean] = top;
        }
    }

    in.close();

    cout << "\n Spell Check Results:\n";
    for (auto it = misspelledIndex.begin(); it != misspelledIndex.end(); ++it)
    {
        const string &w = it->first;
        const vector<string> &cands = it->second;
        cout << w << " Suggestions: ";
        for (auto &c : cands)
            cout << c << "  ";
        cout << "\n";
    }

    return 0;
}
