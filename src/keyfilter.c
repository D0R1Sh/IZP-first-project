#include <stdio.h>
#include <string.h>

/* strings.h - for FIT VUT MERLIN server compatibility,
 * it don't want to work with the standard string.h lib*/

#include <strings.h>
#include <stdbool.h>


/**  Created by Vladyslav Doroshenko during the 1st semester at FIT VUT
 *   https://github.com/D0R1Sh
 *
 *
 *  *   *   *   *   *   *   *   USAGE   *   *   *   *   *   *   *   *
 *                                                                  *
 *  gcc -std=c11 -Wall -Wextra -Werror keyfilter.c -o keyfilter     *
 *  ./keyfilter [prefix] <[text_file]                               *
 *                                                                  *
 *  *   *   *   *   *   *   *   *   *   *   *   *   *   *   *   *   *
 *
 *  @param prefix - first n letters of the string you want to find
 *  @param text_file - file name you want to search prefix in
 */


// makes char uppercase
void make_uppercase(char *c) {
    if ((*c >= 'a') && (*c <= 'z')) {
        *c += 'A' - 'a';
    }
}


/* sorting array using insertion sort algorithm
 * array is sorted by ASCII value, not by alphabet
 */
void sort_array(char *array, size_t string_len) {
    for (size_t i = 1; i < string_len; i++) {
        char ch = array[i];
        size_t j = i;
        while (j > 0 && array[j-1] > ch) {
            array[j] = array[j-1];
            j--;
        }
        array[j] = ch;
    }
}


/* makes string uppercase using make_uppercase function.
 * For each char c given with len of string str_len, -> make this char uppercase
 * using make_uppercase function.
 */
void make_uppercase_string(char *c, size_t str_len) { //
    for (size_t i = 0; i < str_len; i++) { //
        make_uppercase(&c[i]);
    }
}


/* checks whether a string contains banned chars or not, returns bool value.
 * Basic ASCII table starts from 0 and ends on 127. If value of char is not
 * in this range - return false.
 */
bool is_str_correct(char *str, size_t str_len) {
    for (size_t i = 0; i < str_len; i++) {
        if (!(str[i] >= 0 && str[i] <= 127)) {
            return false;
        }
    }
    return true;
}


/** cheks if found letter is already in the array, returns bool value
 * @param arr - given array in which we check that char
 * @param c - given char
 * @param str_len - string length
 */
bool already_exists(char arr[], char c, size_t str_len) {
    for (size_t i = 0; i < str_len; i++) {
        if (arr[i] == c) {
            return true;
        }
    }
    return false;
}


/** delete last char (\n) from a given string
 * @param c - given string
 * @param str_len - string length
 */
void delete_last_char(char *c, size_t str_len) {
    if (c[str_len - 1] == '\n') {
        c[str_len - 1] = '\0';
    }
}


// checks if prefix is empty or not, returns bool value
bool is_empty_prefix(int argc, char *argv[]) {
    if (argc < 2 || *argv[1] == ' ' || *argv[1] == 32 ||
    strlen(argv[1]) == 0 || *argv[1] == '\0' || *argv[1] == 127) {
        return true;
    }
    return false;
}


/* function for empty prefix case handling.
 * if given prefix is empty ->
 * -> print only first letter of each address from given document
 *
 * I hate to see that I have separate logic for empty prefix,
 * but I don't know how to do it differently :/
 */
void empty_prefix(char *c, int *array_max_size, char *enable_array, int *enable_array_counter) {
    while ((fgets(c, *array_max_size, stdin)) != NULL) {
        size_t str_len = strlen(c);

        //skip 1 row if it's empty
        if (str_len == 0) {
            continue;
        }

        delete_last_char(c, str_len);

        // recompute the len of the document string
        str_len = strlen(c);

        // make uppercase document string for case-insensitive comparison
        make_uppercase_string(c, str_len);

        if (already_exists(enable_array, c[0], str_len) == false) {
            enable_array[*enable_array_counter] = c[0];
            *enable_array_counter = *enable_array_counter + 1;
            enable_array[*enable_array_counter] = '\0';
        }
    }

    // @param enable_array_len - length of the enable array AKA how many letters we've found
    size_t enable_array_len = strlen(enable_array);
    sort_array(enable_array, enable_array_len ); // sorting array in alphabetical order
    fprintf(stdout, "Enable: %s\n", enable_array);
}


// check if argument prefix is identical to document string prefix
void is_prefix_match(char *c, char arg_string[], size_t arg_len, size_t *prefix_letters_match_counter){
    for (size_t i = 0; i < arg_len; i++) {
        // check if prefix matches with document string prefix
        if (arg_string[i] == c[i]) {
            *prefix_letters_match_counter = *prefix_letters_match_counter + 1;
        } else {
            break;
        }
    }
}


int main(int argc, char *argv[]) {

    /** @param array_max_size - variable which stores maximum length of the document string
     * and in the same time defines maximum output string length. in our case it's
     * 100 characters and + \n\0
     *
     * @param c - buffer for the stdin function
     * @param arg_len - length of the given argument(prefix),
     * initialized after a short check of its existence and length
     *
     * @param enable_array -  array for the "Enable" letters.
     * size of the array is 102 because there is only 26 letters in eng alphabet + \0 + numbers,
     *
     * @param enable_array_counter - index-tracking variable for Enable chars array
     */

    int array_max_size = 102;
    char c[array_max_size];
    char enable_array[array_max_size];
    enable_array[0] = '\0';
    int enable_array_counter = 0;

    // check if prefix is empty
    if (is_empty_prefix(argc, argv)) {
        empty_prefix(c, &array_max_size, enable_array, &enable_array_counter);
        return 0;
    }

    size_t arg_len = strlen(argv[1]);

    // if given prefix is not valid - throw error in the stderr chanel
    if (is_str_correct(argv[1], arg_len) == false) {
        fprintf(stderr, "unsupported string format found in the argument, got: %s \n", argv[1]);
        return 1;
    }

    // make argument letters capital for case-insensitive algorithm
    make_uppercase_string(argv[1], arg_len);

    /** @param prefix-letters_match_counter - variable for comparison
     * first letters of the document string with prefix
     * @param prefix_match - variable for storing
     * amount of prefixes matched with the document string
     * @param single_match_array - array for storing the string
     * when prefix matched with only 1 string
     * @param full_match - 'flag' variable to track if
     * there is a full prefix-string match
     */
    size_t prefix_letters_match_counter = 0;
    int prefix_match = 0;
    char single_match_array[array_max_size];
    bool full_match = false;

    while (fgets(c, array_max_size, stdin) != NULL) {
        size_t str_len = strlen(c); // length of each string in the document

        // skipping 1 row if it's empty
        if (str_len == 0) {
            continue;
        }

        // deleting last \n char if exists and decreasing length of the string by 1
        delete_last_char(c, str_len);
        str_len = strlen(c);

        /* check if document string is valid
         * if not - throw error in the stderr channel
         */
        if (is_str_correct(c, str_len) == false) {
            fprintf(stderr, "unsupported string found in the document: %s\n", c);
            return 1;
        }

        // skip 1 row if document string is shorter than prefix length
        if (str_len < arg_len) {
            continue;
        }

        // making string uppercase for the case-insensitive algorithm
        make_uppercase_string(c, str_len);

        /* if document string and prefix are identical -
         * print full match once and then just skip
         * 1 row if we have 2 identical addresses in the document
         */
        if (strcasecmp(c, argv[1]) == 0) {
            if (full_match == false) {
                fprintf(stdout, "Found: %s\n", c);
                full_match = true;
            }
            continue;
        }

        // reset the variable after each iteration of the loop
        prefix_letters_match_counter = 0;

        // check if prefixes are identical or not
        is_prefix_match(c, argv[1], arg_len, &prefix_letters_match_counter);

        // check if both prefixes are matching and do the following script if so
        if (prefix_letters_match_counter == arg_len) {
            prefix_match++;

            /* it can be our first and only match so we're copying first matched string
             * to print it fully if that is the case. (See line 280) */
            if (prefix_match == 1) {
                strcpy(single_match_array, c);
            }

            // check if next char is already in the enable_array
            if (already_exists(enable_array, c[arg_len], strlen(enable_array)) == false) {
                enable_array[enable_array_counter] = c[arg_len];
                enable_array_counter++;
                enable_array[enable_array_counter] = '\0';
            }
        }
    }

    // explained at line 265
    if (prefix_match == 1 && full_match == false) {
        fprintf(stdout, "Found: %s\n", single_match_array);
        return 0;
    }

    // @param enable_array_len = length of the enable_array AKA how many letters we've found
    size_t enable_array_len = strlen(enable_array);

    /* if enable_array is not empty - print what we've found.
     * In another case we'll print only "Found:" and then nothing. (See line 200)
     */
    if (enable_array_len  > 0) {
        sort_array(enable_array, enable_array_len );
        fprintf(stdout, "Enable: %s\n", enable_array);
    } else if (enable_array_len  == 0 && full_match == false){
        fprintf(stdout, "Not found\n");
    }

    return 0;
}