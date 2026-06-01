#include <iostream>
#include <fstream>
#include "Table.hpp"
#include "Cell.hpp"

int passedTests = 0;
int failedTests = 0;

void check(bool condition)
{
    condition ? passedTests++ : failedTests++;
}

void testEmptyCell()
{
    Cell c;
    c.setValue("");

    check(c.getType() == CellType::Empty);
}

void testIntCell()
{
    Cell c;
    c.setValue("12");

    check(c.getType() == CellType::Int);
}

void testDoubleCell()
{
    Cell c;
    c.setValue("12.1");

    check(c.getType() == CellType::Double);
}

void testNegativeIntCell()
{
    Cell c;
    c.setValue("-12");

    check(c.getType() == CellType::Int);
}

void testNegativeDoubleCell()
{
    Cell c;
    c.setValue("-12.1");

    check(c.getType() == CellType::Double);
}

void testStringCell()
{
    Cell c;
    c.setValue("Hello");

    check(c.getType() == CellType::String);
}

void testFormulaConstantsCell()
{
    Cell c;
    c.setValue("=1+5");

    check(c.getType() == CellType::Formula);
}

void testFormulaCell()
{
    Cell c;
    c.setValue("=R1C1+R1C2");

    check(c.getType() == CellType::Formula);
}

void testSetValue()
{
    Cell c;
    c.setValue("Hello");

    check(c.getValue() == "Hello");
}

void testOpen()
{
    Table t;
    t.open("test_open.txt");

    check(t.isOpen());
}

void testClose()
{
    Table t;
    t.open("test_open.txt");
    t.close();

    check(!t.isOpen());
}

void testGetFileName()
{
    Table t;
    t.open("testOne.txt");

    check(t.getFileName() == "testOne.txt");
}

void testEditCell()
{
    Table t;
    t.edit(0, 0, "123");

    check(t.getCell(0, 0) == "123");
}

void testResizeRows()
{
    Table t;

    t.edit(4, 0, "10");

    check(t.getRows() == 5);
}

void testResizeCols()
{
    Table t;

    t.edit(0, 4, "10");

    check(t.getCols() == 5);
}

void testSaveAs()
{
    Table t;

    t.edit(0, 0, "100");
    t.saveAs("save_test.txt");

    std::ifstream file("save_test.txt");

    check(file.good());
}

/*
int main()
{
    testEmptyCell();
    testIntCell();
    testDoubleCell();
    testNegativeIntCell();
    testNegativeDoubleCell();
    testStringCell();
    testFormulaConstantsCell();
    testFormulaCell();
    testSetValue();

    testOpen();
    testClose();
    testGetFileName();
    testEditCell();
    testResizeRows();
    testResizeCols();
    testSaveAs();

    std::cout << "Passed: " << passedTests << '\n';
    std::cout << "Failed: " << failedTests << '\n';

    return failedTests == 0 ? 0 : 1;
}
    */