#include "pch.h"
#include "CppUnitTest.h"

#include "../main-project/internet_protocol.h"
#include "../main-project/processing.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace unittestproject
{
	TEST_CLASS(unittestproject)
	{
	public:
		TEST_METHOD(TestSingleSession)
		{
			internet_protocol rec = { { 8, 0, 0 },{ 8, 10, 30 }, 1000, 500, "C:\\Program Files\\Skype\\Skype.exe" };
			internet_protocol* arr[] = { &rec };
			Assert::AreEqual(630, process(arr, 1, "C:\\Program Files\\Skype\\Skype.exe"));
		}

		TEST_METHOD(TestMultipleSessionsAndOtherPrograms)
		{
			internet_protocol r1 = { { 10, 0, 0 },{ 10, 1, 0 }, 500, 100, "C:\\Skype.exe" };
			internet_protocol r2 = { { 11, 0, 0 },{ 11, 30, 0 }, 2000, 500, "C:\\Chrome.exe" };
			internet_protocol r3 = { { 12, 0, 0 },{ 12, 2, 30 }, 800, 200, "C:\\Skype.exe" };
			internet_protocol* arr[] = { &r1, &r2, &r3 };
			Assert::AreEqual(210, process(arr, 3, "C:\\Skype.exe"));
		}

		TEST_METHOD(TestProgramNotFound)
		{
			internet_protocol rec = { { 9, 0, 0 },{ 9, 5, 0 }, 1000, 500, "C:\\Chrome.exe" };
			internet_protocol* arr[] = { &rec };
			Assert::AreEqual(0, process(arr, 1, "C:\\Opera.exe"));
		}

		TEST_METHOD(TestMidnightCrossover)
		{
			internet_protocol rec = { { 23, 50, 0 },{ 0, 10, 0 }, 3000, 1000, "C:\\Steam.exe" };
			internet_protocol* arr[] = { &rec };
			Assert::AreEqual(1200, process(arr, 1, "C:\\Steam.exe"));
		}
	};
}