English Spell Checker
Overview

This is a C++ based English spell checker that identifies misspelled words in a text document and suggests probable corrections. It leverages edit distance (Levenshtein distance with transposition) to generate candidate words and ranks them based on similarity.

Features

Detects misspelled words from any English text file.

Generates up to 5 probable candidate corrections for each misspelled word.

Supports basic operations for corrections:

Insertion

Deletion

Substitution

Transposition

Stores dictionary in memory for fast lookup.

Lightweight and simple C++ implementation, no external dependencies required.

Requirements

C++17 compiler (tested with g++ and MinGW).

dictionary.txt file containing English words (one word per line).

Input text file (sample.txt) for spell checking.

File Structure
Spell_Checker/
│
├── spell_checker.cpp      # Main C++ program for English spell checker
├── dictionary.txt         # English dictionary file
├── sample.txt             # Sample input text file
└── README.md              # This file

Compilation

Compile using g++ with C++17 standard:

g++ spell_checker.cpp -o spell_checker -std=c++17

Usage

Run the program from the command line:

./spell_checker


Sample output:

Loading dictionary...
Loaded 173,884 words.

Spell Check Results:
teh Suggestions: the  they  ten  then  them  
recieve Suggestions: receive  deceiver  recede  relieve  revise


The program prints all misspelled words along with up to 5 suggested corrections.

How it Works

Dictionary Loading:
Loads all words from dictionary.txt into memory using an unordered set for fast lookup.

Text Processing:
Reads the input file word by word, cleans each word by removing punctuation and converting to lowercase.

Misspelled Word Detection:
If a word is not found in the dictionary, it is considered misspelled.

Candidate Generation:

Computes the edit distance between the misspelled word and all dictionary words.

Considers words with a distance ≤ 2 as potential corrections.

Ranks candidates by minimum edit distance and selects the top 5 suggestions.

Notes

Ensure both dictionary and text files are encoded in UTF-8.

This spell checker is designed for English text only.


for screenhots of output and dictionary.txt please refer to 
https://www.github.com/rahulop5/spellchecker