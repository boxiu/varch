#include <stdio.h>
#include <string.h>
#if defined(TEST_TARGET_tool)
#include <varch/command.h>
#include <varch/unitt.h>
#include <varch/tool.h>
#else  
#include "init.h"
#include "command.h"
#include "unitt.h"
#include "kern.h"
#include "tool.h"
#endif

/************************************************************************************/
/************************************* Unit Test ************************************/
/************************************************************************************/

// #define EXIT_TEST
extern uint64_t unitt_clock(void);

static int test_0(void)
{
    for (int i = 0; i < 100; i++)
    {
        if (0) 
        {
            
            #if defined (EXIT_TEST)
            exit(0);
            #endif 
            return UNITT_E_FAIL;
        }
    }
    
    return UNITT_E_OK;
}

static void unitt_task(void)
{
    static UNITT_TCASE rand_tests[] = {
        UNITT_TCASE(test_0),
        // UNITT_TCASE(test_1),
        // UNITT_TCASE(test_2),
    };

    static UNITT suites[] = {
        { "xxx suite", rand_tests, sizeof(rand_tests) / sizeof(rand_tests[0]) , unitt_clock },
    };

    UNITT_EXE(suites);
}

/************************************************************************************/
/************************************* Base Test ************************************/
/************************************************************************************/

static void test_GetStringHex(void)
{
    char out[12];
    for (int i = 0; i < 3; i++)
    {
        int len = GetStringHex("12 34 56 78 89 ", -1, out, 12);
        if (len >= 0)
        {
            printf("len %d\r\n", len);
            for (int i = 0; i < len; i++)
            {
                printf("%02X ", (char)(out[i]) & 0xFF);
            }
            printf("\r\n");
        }
        else
        {
            printf("error %d\r\n", len);
        }
    }
    
    char a[4] = {0x10, 0xFF, 0x45, 0x1F};
    char buffer[1024];
    ToStringHex(a, 4, buffer, 1024);
    printf("%s\r\n", buffer);
}

static void test_ASSERT(void)
{
    ASSERT(0 == 1);
}

static void test_print(void)
{
    char c = 'c';
    int i = 123;
    float f = 3.14;
    char *s = "string";

    printChar(c);
    printInt(i);
    printFloat(f);
    printString(s);
}

static void test_base(void)
{
    // test_GetStringHex();
    // test_ASSERT();
    test_print();
}

/************************************************************************************/
/*************************************  Command  ************************************/
/************************************************************************************/

static void usage(void)
{
    printf(
"Usage: tool [opt] [arg] ...\n"
"\n"
"options:\n"
"    -e <execute>        Specifies the function to execute, the default is the <base> test\n"
"                        <base>      Test base function\n"
"                        <ut>        Unit test\n"
"    -h                  Print help\n"
"    -v                  Print version\n"
"    -u [<period>]       Unit test period, unit ms, the default is 1000ms\n"
"\n"

    );
}

static int test(int argc, char *argv[])
{
    char *execute = NULL;
    int ut_period = 1000;

    /* reset getopt */
    command_opt_init();

    while (1)
    {
        int opt = command_getopt(argc, argv, "e:hvu::");
        if (opt == -1) break;

        switch (opt) 
        {
        case 'u' :
            if (command_optarg) ut_period = atoi(command_optarg);
            break;
        case 'e' :
            execute = command_optarg;
            break;
        case 'v' :
            printf("tool version %d.%d.%d\r\n", TOOL_V_MAJOR, TOOL_V_MINOR, TOOL_V_PATCH);
            return 0;
        case '?':
            printf("Unknown option `%c`\r\n", command_optopt);
            return -1;
        case 'h' : 
        default:
            usage();
            return 0;
        }
    }

    if (execute)
    {
        if (!strcmp(execute, "base"))
        {
            test_base();
        }
        else if (!strcmp(execute, "ut"))
        {
            srand((unsigned int)time(NULL));
            #if defined(TEST_TARGET_tool)
            while (1)
            {
                unitt_task();
                usleep(1000 * ut_period);
            }
            #else  
            printf("create task %d\r\n", task_create(ut_period, unitt_task));
            #endif
        }
    }
    else  
    {
        test_base();
    }
    
    return 0;
}

/************************************************************************************/
/************************************ Test entry ************************************/
/************************************************************************************/

#if defined(TEST_TARGET_tool)
int main(int argc, char *argv[])
{
    return test(argc, argv);
}
#else 
void test_tool(void)
{
    command_export("tool", test);
}
init_export_app(test_tool);
#endif 

