/*******************************************************
 * CS 2130 Homework 7
 * Fall 2025 - Writing C
 *
 * Computing ID: YOURID
 * Sources: Cite your sources, including any GenAI
 *          usage.  (See syllabus for full details)
 *******************************************************/

// ===============================================
// Write your functions here:

// TODO: Write functions here
#include <string.h> //strlen,strdup
#include <ctype.h> //toupper
#include <stdio.h> //printf
#include <stdlib.h> //free, malloc (and sometimes strdup)
void capitalize(char *arg){
	int length = strlen(arg);

	int i = 0;
	while(i < length){
	char *value = arg + i; //becomes the address of one of the string characters
	*value = toupper(*value); //changes the value at address toupper()
	i+=1; //moves to next character
	}
}

void fibarray(unsigned char *dest, unsigned num){
	unsigned char *value; //i forgot to write comments, but it basically handles the case where num = 0 or 1, then it just iterates through a double fib loop until it i reaches num
	if (!num){
		return;
		}
	else if(num == 1){
		value = dest;
		*value = 1;
		return;
	}
	else{
		unsigned char fib1 = 1;
		unsigned char fib2 = 1;
		int i = 1;
		value = dest;
		*value = 1;
	while(i < num){
		fib2 += fib1;
		value += 1;
		*value = fib1;
		i += 1;
	if(i < num){
		fib1 += fib2;
		value += 1;
		*value = fib2;
		i += 1;
	}
	else{
		return;}
		
	}
}
}

// returns 64-bit value on LP64 platforms (Linux/macOS).
// If you want full portability, see the uint64_t version below.
unsigned long binterleave(unsigned x, unsigned y) {
    unsigned long out = 0UL;          // must be 64-bit
    for (unsigned i = 0; i < 32; ++i) {
        unsigned long xb = (unsigned long)((x >> i) & 1U);
        unsigned long yb = (unsigned long)((y >> i) & 1U);
        out |= xb << (2*i);           // x's bit i goes to bit 2*i
        out |= yb << (2*i + 1);       // y's bit i goes to bit 2*i+1
    }
    return out;
}

void reverse(int *arr, unsigned length){ //a copy array was created that essentially was the first reversed num of the original array, then i just made the elements in the original array equal to that of the new array but only up to the length
	int newarray[length];
	int newval = 0;
	for(int i = length - 1; i >= 0; --i){
	newarray[newval] = arr[i];
	newval += 1;
	}

	for(int j = 0; j < length; j++){
	arr[j] = newarray[j];
	}
}

void push0(int *arr, unsigned length) {
    unsigned insert_pos = 0;

    // First pass: copy nonzero values forward
    for (unsigned i = 0; i < length; i++) {
        if (arr[i] != 0) {
            arr[insert_pos++] = arr[i];
        }
    }

    // Second pass: fill the rest with zeros
    while (insert_pos < length) {
        arr[insert_pos++] = 0;
    }
}


// %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
// Update the followng main function to test your
// code.  You should test normal input values as
// well as edge cases.  Do NOT rely only on the
// Gradescope submission site, as submissions are
// limited.
// Note: You must leave this comment block to ensure
// proper grading of your submission.


int main() {
    // TODO: Add tests here
int x[] = {1, 7, 3, 2, 0, 5, 0, 8, 0, 7, 5, 6, 8, 8, 7, 7, 2, 9};
for (int i=0; i<18; i+=1) printf("%d ", x[i]); printf("\n");
push0(x, 15);
for (int i=0; i<18; i+=1) printf("%d ", x[i]); printf("\n");

}
