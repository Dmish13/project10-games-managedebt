// Daniel Misherky
// U93099650
// This program will read a csv file given by the user
// and sort the games in the file by review score in descending order
// it will then write the sorted games to a new file called result.csv

#include <stdio.h>
#include <ctype.h> // for isspace()
#include <string.h> // for strcmp()
#include <stdlib.h> // for qsort()

#define MAX_GAMES 1000 // maximum number of game in file
#define MAX_LENGTH 100 // maximum length of any string field in file

struct game // structure to hold game information
{
    char title[MAX_LENGTH]; // game title
    char genre[MAX_LENGTH]; // game genre
    int review_score; // game review score
    double used_price; // game price
    char console[MAX_LENGTH]; // game console
    char rating[MAX_LENGTH]; // game age rating

};

int read_line(char *str, int n); // initializes function to read a line of text from the user
int compare_review_score(const void *p, const void *q); // initializes function to compare review scores of two games

int main()
{
    FILE *fp; // initialize file pointer
    printf("Enter file name: "); // prompt user for file name
    char filename[MAX_LENGTH]; // initialize string to hold file name
    read_line(filename, MAX_LENGTH); // calls read line function to read file name
    fp = fopen(filename, "r"); // open file for reading

    if(fp==NULL) // checks if file exists
    {
        printf("Error opening file\n");
        return 1; // if it doesn't it ends program
    }

    struct game list[MAX_GAMES]; // initialize array of game structures to hold all games in file
    int i=0; // initialize counter/index for games read in file

    while(!feof(fp) && !ferror(fp) && i<MAX_GAMES) // loop to read all games in file until end, error, or length exceeds maximum
    {
        if(fscanf(fp, "%[^,],%[^,],%d,%lf,%[^,],%[^\n]\n", list[i].title, 
        list[i].genre, &list[i].review_score, &list[i].used_price, 
        list[i].console, list[i].rating)==6) // read in game information from file
        {
            i++; // increment counter/index for games read in file
        }
    }

    fclose(fp); // closes file after reading

    qsort(list, i, sizeof(struct game), compare_review_score); // sorts the games in the list by review score in descending order

    FILE *output = fopen("result.csv", "w"); // writes output to a file called result.csv
    
    if(output==NULL) // checks if there is an error opening the output file
    {
        printf("Error opening output file\n");
        return 1; // if there is it ends program
    }

    for(int j = 0; j < i; j++) // for loop that goes through array of games
    {
        fprintf(output, "%s,%s,%d,%.2lf,%s,%s\n", 
        list[j].title, list[j].genre, list[j].review_score, 
        list[j].used_price, list[j].console, list[j].rating); // writes all games to output file
    }

    fclose(output); // closes output file after writing
    
    return 0;
}

int compare_review_score(const void *p, const void *q) // function to compare review scores of two games, used for qsort
{
    const struct game *p1 = p; // type casting for p, q
    const struct game *p2 = q;
    if(p1->review_score < p2->review_score) // compares review scores of two games
    {
        return 1; // returns 1 if the first game has a lower review score than second game, since we want to sort in descending order
    }
    else if(p1->review_score > p2->review_score)
    {
        return -1; // returns -1 if the first game has a higher review score than second game
    }
    else
    {
        return 0; // returns 0 if the review scores are equal
    }
}


int read_line(char *str, int n)
{
    int ch; int i = 0; // initializes counter for number of characters read
    while(isspace(ch = getchar())); // goes through all whitespace characters until it finds a non-whitespace character

    *str++ = ch; // copies the non-whitespace character to the string
    i++; // updates the counter for number of characters read

	while ((ch = getchar()) != '\n') // loop to read all characters until it finds a newline character
    { 
		if (i < n) // if the number of characters read is less than the maximum length
        {
		    *str++= ch; // copies the character to the string
	        i++; // updates the counter for number of characters read
        }
    }
    *str = '\0';  // terminates string
    return i;  //number of characters stored
}