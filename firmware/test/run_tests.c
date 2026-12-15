#include "test.h"

int test_failures;
const char *test_current;

extern const test_case mode_tests[];
extern const test_case dac_tests[];
extern const test_case channels_tests[];
extern const test_case eeprom_tests[];
extern const test_case inputs_tests[];

int main(void)
{
    const test_case *suites[] = { mode_tests, dac_tests, channels_tests, eeprom_tests, inputs_tests };
    int run = 0, failed_tests = 0;

    for (size_t s = 0; s < sizeof(suites) / sizeof(suites[0]); s++)
    {
        for (const test_case *t = suites[s]; t->name; t++)
        {
            int before = test_failures;
            test_current = t->name;
            t->fn();
            run++;
            if (test_failures != before)
                failed_tests++;
            printf("%s %s\n", test_failures == before ? "ok  " : "FAIL", t->name);
        }
    }

    printf("\n%d tests, %d failed\n", run, failed_tests);
    return failed_tests ? 1 : 0;
}
