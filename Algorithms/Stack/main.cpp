#include <iostream>
#include <cstdio>
#include <string>
#include "Stack.h"

int main(int argc, char** argv) 
{
	// Check amount of parameters (argc)
	if(argc < 2)
	{
		std::cout << "Not enough arguments! You called: " << argv[0] << std::endl;
		return EXIT_FAILURE;
	}
	else
	{
		std::cout << "OK, You called: " << argv[0] << " " << argv[1] << std::endl;

		FILE* fp = NULL;
		errno_t error = fopen_s(&fp, argv[1], "r");

		if (fp == NULL) 
		{
			std::cout << "Error opening file: " << argv[1] << std::endl;

			return EXIT_FAILURE;
		}

		char c;
		Stack<std::string> s;
		bool valid = true;

		// Void elements (no closing tag)
		const std::string voidTags[] = { "area", "base", "br", "col", "embed", "hr", "img", "input", "link", "meta", "param", "source", "track", "wbr" };
		const int voidTagCount = sizeof(voidTags) / sizeof(voidTags[0]);

		// Now start reading the file one char at a time:
		while(valid && (c = std::fgetc(fp)) != EOF)
		{
			if(c != '<')
			{
				continue;
			}

			// First char inside the tag
			c = std::fgetc(fp);

			// Skip comments and <!DOCTYPE ...>
			if(c == '!')
			{
				while (c != '>' && c != EOF)
				{
					c = std::fgetc(fp);
				}
				continue;
			}

			// Check if it is a closing tag
			bool isClosing = false;
			if(c == '/')
			{
				isClosing = true;
				c = std::fgetc(fp);   // move to the first char of the tag name
			}
			
			// Read the tag name until whitespace, '>' or '/'
			std::string tag;
			while (c != EOF && !std::isspace(c) && c != '>' && c != '/')
			{
				tag += static_cast<char>(std::tolower(c));   // case-insensitive
				c = std::fgetc(fp);
			}

			// Skip possible attributes 
			while (c != '>' && c != EOF)
			{
				c = std::fgetc(fp);
			}

			// Pop/Push logic
			if(isClosing)
			{
				if(s.IsEmpty())
				{
					std::cout << "Invalid: </" << tag << "> has no matching opening tag" << std::endl;
					valid = false;
				}
				else
				{
					std::string top = s.Pop();

					if(top != tag)
					{
						std::cout << "Invalid: expected </" << top << "> but found </" << tag << ">" << std::endl;
						valid = false;
					}
				}
			}
			else
			{
				// Void check
				bool isVoid = false;

				for(int i = 0; i < voidTagCount; i++)
				{
					if(tag == voidTags[i])
					{
						isVoid = true;
						break;
					}
				}

				// Push() if not void tag
				if(!isVoid)
				{
					s.Push(tag);   
				}
			}
		}

		std::cout << std::endl;

		std::fclose(fp);	// Remember to colse the file!

		if(valid && s.IsEmpty())
		{
			std::cout << "HTML is valid" << std::endl;
		}
		else
		{
			std::cout << "HTML is NOT valid: <" << s.Pop() << "> is never closed" << std::endl;
		}

		return EXIT_SUCCESS;
	}
}