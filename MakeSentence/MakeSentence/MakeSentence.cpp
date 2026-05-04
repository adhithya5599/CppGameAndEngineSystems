#ifdef _DEBUG
#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <stdio.h>
#include <crtdbg.h>
#include <malloc.h>
#else
#include <stdlib.h>
#endif // _DEBUG
#include <string.h>

//#define SAMPLE_STRINGS

struct CombineStringList
{
	char* inputString;
	size_t inputStringLength;
	CombineStringList* nextNode;
};

size_t GetStringLength(const char* i_input)
{
	size_t lengthOfString = 0;
	for (int i = 0; i_input[i] != '\0'; i++)
	{
		lengthOfString++;
	}
	return lengthOfString;
}

CombineStringList* AddToList(CombineStringList* i_head, char* i_Input,
	const size_t i_length)
{
	CombineStringList* tempHead = i_head;
	CombineStringList* newList = (CombineStringList*)malloc(sizeof(CombineStringList));

	newList->inputString = i_Input;
	newList->inputStringLength = i_length;
	newList->nextNode = nullptr;

	if (tempHead == nullptr)
	{
		return newList;
	}
	while (tempHead->nextNode != nullptr)
	{
		tempHead = tempHead->nextNode;
	}
	tempHead->nextNode = newList;
	return i_head;
}

char* MakeSentence(CombineStringList* i_headList, const size_t i_totalStringLength,
	const int i_countOfStrings)
{
	CombineStringList* tempHead = i_headList;
	
	char* sentence = (char*)malloc((i_totalStringLength + i_countOfStrings) * sizeof(char));
	
	char* headSentence = sentence;
	while (tempHead != nullptr)
	{
		
		for (size_t i = 0; i < tempHead->inputStringLength; i++)
		{
			*headSentence = tempHead->inputString[i];
			headSentence++;
		}

		if (tempHead->nextNode != nullptr)
		{
			*headSentence = ' ';
		}
		else
		{
			*headSentence = '.';
		}
		headSentence++;
		tempHead = tempHead->nextNode;
	}
	*headSentence = '\0';
	return sentence;
}

int main()
{
	struct CombineStringList* headList = nullptr;
	size_t totalStringLength = 0;
	int countOfStrings = 0;

#ifdef SAMPLE_STRINGS	
	// a sample set of words
	const char* strings[] = {
		"This",
		"is",
		"a",
		"test",
		NULL
	};
#else
	do
	{
		// a temporary input buffer.
		const size_t	lenInput = 128;
		//char			Input[lenInput];
		char* Input = (char*)malloc(lenInput * sizeof(char));
		// ask the user for a word.
		printf("Enter a word for the sentence, empty to end: ");
		gets_s(Input, lenInput);
		size_t inputStringLength = GetStringLength(Input);
		if (inputStringLength > 0)
		{
			countOfStrings++;
			// if the entered a word add it to the list.
			char* newInput = (char*)realloc(Input, inputStringLength * sizeof(char));
			// you need to duplicate the string the user input (Input)
			// store it in a linked list or array until the user
			headList = AddToList(headList, newInput, inputStringLength);
			totalStringLength += inputStringLength + 1;
			// enters an empty input
		}
		else
		{
			// if not break out of the do / while loop
			break;
		}

	} while (1);

	// once all of the strings have been input then need to be put
	// into a const char * [] as above so they can be passed to MakeSentence()
#endif

	// MakeSentence() is the function we need to implement.
	// it should take in an array of words and create a sentence,
	// allocating EXACTLY enough memory for the resultant string.
	// it should use malloc() to allocate the memory.
	// it can use no other CRT or STL functions.
	char* pSentence = MakeSentence(headList, totalStringLength, countOfStrings);

	// print out the sentence
	printf("The Sentence is: %s", pSentence);

	// free the memory it allocated.
	free(headList);
	free(pSentence);

	// in a Debug build check for memory leaks.
#if defined(_DEBUG)
	_CrtDumpMemoryLeaks();
#endif // _DEBUG

	return 0;
}