#include <unity.h>

void setUp() {}
void tearDown() {}

void test_native_toolchain_works() {
    TEST_ASSERT_EQUAL_INT(3, 1 + 2);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_native_toolchain_works);
    return UNITY_END();
}

