#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "LinkedList.h"
#include "Scrabble.h"

/////////////STRUCTURE UTILISEE DANS MATCH///////////////////
typedef struct OCCLETTER_t
{
    int occ;
    char letter;
} OCCLETTER;
/////////////////////////////////////////////////////////////

struct ScrabbleDict_t
{
    List *words;
};

static bool match(const char *letters, char *word)
{
    size_t nbLetters = strlen(letters);
    size_t lengthWord = strlen(word);

    if (lengthWord > nbLetters)
        return false;

    const unsigned NB_ALPHABET = 26;
    const unsigned A_VAL = 97;
    const unsigned Z_VAL = 122;

    OCCLETTER alphabet[NB_ALPHABET];

    for (unsigned i = 0; i < NB_ALPHABET; i++)
    {
        OCCLETTER tmp;
        tmp.occ = 0;
        tmp.letter = A_VAL + i;
        alphabet[i] = tmp;
    }

    for (unsigned i = 0; i < nbLetters; i++)
    {
        if ((unsigned)letters[i] >= A_VAL && (unsigned)letters[i] <= Z_VAL)
        {
            alphabet[letters[i] - A_VAL].occ++;
        }
    }
    for (unsigned i = 0; i < lengthWord; i++)
    {
        if ((unsigned)word[i] >= A_VAL && (unsigned)word[i] <= Z_VAL)
        {
            if (alphabet[word[i] - A_VAL].occ > 0)
            {
                alphabet[word[i] - A_VAL].occ--;
            }
            else
            {
                return false;
            }
        }
    }
    return true;
}

ScrabbleDict *scrabbleCreateDict(List *words)
{
    ScrabbleDict *sd = malloc(sizeof(ScrabbleDict));
    if (!sd)
        return NULL;

    sd->words = words;

    return sd;
}

void scrabbleFreeDict(ScrabbleDict *sd)
{
    free(sd);
}

char *scrabbleFindLongestWord(ScrabbleDict *dict, const char *letters)
{
    char *longestWord = NULL;
    size_t longestLength = 0;

    for (Node *p = llHead(dict->words); p != NULL; p = llNext(p))
    {
        char *word = llData(p);
        if (match(letters, word))
        {
            size_t length = strlen(word);

            if (length > longestLength)
            {
                longestWord = word;
                longestLength = length;
            }
        }
    }

    return longestWord;
}
