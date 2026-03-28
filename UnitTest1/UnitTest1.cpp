#include "pch.h"
#include "CppUnitTest.h"
#include "../lab11_2A/lab11_2A.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(TestMethod1)
        {
            char fname[] = "test_data.dat";
            ofstream f(fname, ios::binary);

            Student s1 = { "I", 1, COMPUTER_SCIENCE, 5, 4, 5 };
            Student s2 = { "P", 1, INFORMATICS, 3, 5, 5 };

            f.write((char*)&s1, sizeof(Student));
            f.write((char*)&s2, sizeof(Student));


            f.close();

            int result = CountWithoutThrees(fname);

            remove(fname);
            Assert::AreEqual(1, result);
        }
    };
}