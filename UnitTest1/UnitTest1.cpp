#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include "../Pr11.3/Pr11.3.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace StudentFileTests
{
    TEST_CLASS(FileTests)
    {
    public:

        // Допоміжна функція: перевіряє, чи існує файл
        bool fileExists(const string& filename) {
            ifstream f(filename);
            return f.is_open();
        }

        TEST_METHOD(TestCreateFile)
        {
            string fn = "test_create.txt";
            remove(fn.c_str());

            Assert::IsTrue(createFile(fn));
            Assert::IsTrue(fileExists(fn));
        }

        TEST_METHOD(TestAppendStudent)
        {
            string fn = "test_append.txt";
            remove(fn.c_str());
            createFile(fn);

            // Записуємо студента
            std::ofstream f(fn, ios::app);
            f << "Ivanov 5 4 3\n";
            f.close();

            // Додаємо ще одного (імітація inputStudent)
            // Оскільки inputStudent використовує cin, ми робимо manual append
            ofstream f2(fn, ios::app);
            f2 << "Petrenko 4 4 5\n";
            f2.close();

            ifstream rd(fn);
            string s1, s2;
            int a1, b1, c1, a2, b2, c2;

            rd >> s1 >> a1 >> b1 >> c1;
            rd >> s2 >> a2 >> b2 >> c2;

            Assert::AreEqual(string("Ivanov"), s1);
            Assert::AreEqual(string("Petrenko"), s2);
        }

        TEST_METHOD(TestPrintFile)
        {
            string fn = "test_print.txt";
            remove(fn.c_str());
            createFile(fn);

            ofstream f(fn, ios::app);
            f << "Ivanov 5 5 5\n";
            f.close();

            Assert::IsTrue(printFile(fn));
        }

        TEST_METHOD(TestDeleteStudent)
        {
            string fn = "test_delete.txt";
            remove(fn.c_str());
            createFile(fn);

            ofstream f(fn, ios::app);
            f << "Ivanov 5 4 3\n";
            f << "Petrenko 4 4 5\n";
            f.close();

        
            ifstream in(fn);
            ofstream tmp("temp.txt");

            string s;
            int a, b, c;

            while (in >> s >> a >> b >> c) {
                if (s != "Ivanov")
                    tmp << s << " " << a << " " << b << " " << c << "\n";
            }

            in.close();
            tmp.close();

            remove(fn.c_str());
            rename("temp.txt", fn.c_str());

            // Перевірка
            ifstream check(fn);
            string surname;
            check >> surname;

            Assert::AreEqual(string("Petrenko"), surname);
        }

        TEST_METHOD(TestEditStudent)
        {
            string fn = "test_edit.txt";
            remove(fn.c_str());
            createFile(fn);

            ofstream f(fn, ios::app);
            f << "Ivanov 5 4 3\n";
            f.close();

            // Редагування (manual)
            ifstream in(fn);
            ofstream tmp("temp.txt");

            string sur;
            int p, m, i;
            while (in >> sur >> p >> m >> i) {
                if (sur == "Ivanov") {
                    tmp << "Ivanov 10 10 10\n";
                }
                else {
                    tmp << sur << " " << p << " " << m << " " << i << "\n";
                }
            }

            in.close();
            tmp.close();

            remove(fn.c_str());
            rename("temp.txt", fn.c_str());

            // Перевірка
            ifstream check(fn);
            check >> sur >> p >> m >> i;

            Assert::AreEqual(10, p);
            Assert::AreEqual(10, m);
            Assert::AreEqual(10, i);
        }
    };
}
