from gensim.corpora import WikiCorpus

def main():
    wiki = WikiCorpus('simplewiki-latest-pages-articles.xml.bz2', dictionary={})
    with open('wiki_text.txt', 'w', encoding='utf-8') as f:
        for i, text in enumerate(wiki.get_texts()):
            f.write(' '.join(text) + '\n')
            if (i + 1) % 10000 == 0:
                print(f'Processed {i + 1} articles')

if __name__ == '__main__':
    main()
