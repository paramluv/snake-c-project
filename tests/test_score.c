
#include <stdio.h>
#include <assert.h>
#include "score.h"

void write_test_file(const char *content)
{
    FILE *file = fopen("highscore.txt", "w");

    assert(file != NULL);

    fprintf(file, "%s", content);

    fclose(file);
}

int main(void)
{
    remove("highscore.txt");

    assert(score_load() == 0);
    printf("Test 1 passed: Missing file\n");

    assert(score_save(25) == true);
    assert(score_load() == 25);
    printf("Test 2 passed: Save and load\n");

    assert(score_save(100) == true);
    assert(score_load() == 100);
    printf("Test 3 passed: Update score\n");

    write_test_file("hello");
    assert(score_load() == 0);
    printf("Test 4 passed: Invalid text\n");

    write_test_file("-50");
    assert(score_load() == 0);
    printf("Test 5 passed: Negative score\n");

    write_test_file("");
    assert(score_load() == 0);
    printf("Test 6 passed: Empty file\n");

    write_test_file("25abc");
    assert(score_load() == 0);
    printf("Test 7 passed: Mixed characters\n");

    write_test_file("999999999999999999999");
    assert(score_load() == 0);
    printf("Test 8 passed: Integer overflow\n");

    assert(score_save(100) == true);
    assert(score_save(-10) == false);
    assert(score_load() == 100);
    printf("Test 9 passed: Reject negative saving\n");

    remove("highscore.txt");

    printf("\nAll 9 tests passed!\n");

    return 0;
}
