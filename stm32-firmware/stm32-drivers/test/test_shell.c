#include <string.h>
#include "unity.h"
#include "shell.h"

void setUp(void)
{
}
void tearDown(void)
{
}

void test_splits_a_simple_command(void){
    char line[] = "led on";
    char *argv[SHELL_MAX_ARGS];
    TEST_ASSERT_EQUAL_UINT32(2U,shell_tokenize(line,argv,SHELL_MAX_ARGS));
    TEST_ASSERT_EQUAL_STRING("led",argv[0]);
    TEST_ASSERT_EQUAL_STRING("on",argv[1]);
}

void test_extra_spaces_and_tabs_are_ignored(void)
{
    char line[] = "   led \t  off  ";
    char *argv[SHELL_MAX_ARGS];
    TEST_ASSERT_EQUAL_UINT32(2U, shell_tokenize(line, argv, SHELL_MAX_ARGS));
    TEST_ASSERT_EQUAL_STRING("led", argv[0]);
    TEST_ASSERT_EQUAL_STRING("off", argv[1]);
} 

void test_empty_and_blank_lines_give_zero_words(void){
    char empty[] = "";
    char blank[] = "   \t";
    char *argv[SHELL_MAX_ARGS];
    TEST_ASSERT_EQUAL_UINT32(0U,shell_tokenize(empty,argv,SHELL_MAX_ARGS));
    TEST_ASSERT_EQUAL_UINT32(0U,shell_tokenize(blank,argv,SHELL_MAX_ARGS));
}
void test_a_single_word(void)
{
    char line[] = "help";
    char *argv[SHELL_MAX_ARGS];
    TEST_ASSERT_EQUAL_UINT32(1U, shell_tokenize(line, argv, SHELL_MAX_ARGS));
    TEST_ASSERT_EQUAL_STRING("help", argv[0]);
}
 
void test_more_words_than_slots_are_ignored(void)
{
    char line[] = "a b c d e f";
    char *argv[SHELL_MAX_ARGS];
    TEST_ASSERT_EQUAL_UINT32(SHELL_MAX_ARGS, shell_tokenize(line, argv, SHELL_MAX_ARGS));
    TEST_ASSERT_EQUAL_STRING("d", argv[3]);
}
 
void test_null_arguments_are_safe(void)
{
    char line[] = "x";
    char *argv[SHELL_MAX_ARGS];
    TEST_ASSERT_EQUAL_UINT32(0U, shell_tokenize(NULL, argv, SHELL_MAX_ARGS));
    TEST_ASSERT_EQUAL_UINT32(0U, shell_tokenize(line, NULL, SHELL_MAX_ARGS));
}

int main(void){
    UNITY_BEGIN();
    RUN_TEST(test_splits_a_simple_command);
    RUN_TEST(test_extra_spaces_and_tabs_are_ignored);
    RUN_TEST(test_empty_and_blank_lines_give_zero_words);
    RUN_TEST(test_a_single_word);
    RUN_TEST(test_more_words_than_slots_are_ignored);
    RUN_TEST(test_null_arguments_are_safe);
    return UNITY_END();
}