unique_words = set()

with open('wiki_text.txt', 'r', encoding='utf-8') as f:
    for line in f:
        unique_words.update(line.strip().split())

with open('dictionary.txt', 'w', encoding='utf-8') as f:
    for word in sorted(unique_words):
        f.write(word + '\n')
