
#include <iostream>
#include <cassert>
#include <random>
#include "RedBlackTree.h"

using namespace std;

void TestSimpleConstructor(){
	cout << "Testing Simple Constructor... " << endl;
	RedBlackTree rbt = RedBlackTree();
	//cout << "empty r-b-tree: " << rbt.ToInfixString() << endl;
	assert(rbt.ToInfixString() == "");
	
	cout << "PASSED!"<< endl << endl;
}

void TestConstructor(){
	cout << "Testing Constructor W/Int Input..." << endl;
	RedBlackTree rbt = RedBlackTree(15);
	assert(rbt.ToPrefixString() == " B15 ");

	cout << "PASSED!"<< endl << endl;
}

void TestInsertFirstNode(){
	cout << "Testing Insert One Node..." << endl;
	RedBlackTree rbt = RedBlackTree();
	rbt.Insert(30);
	//cout << "rbt: " << rbt.ToPrefixString() << endl;
	assert(rbt.ToPrefixString() == " B30 ");

	cout << "PASSED!" << endl << endl;
}


void TestInsertSecondNode(){
	cout << "Testing Insert Second Node..." << endl;
	RedBlackTree *rbt = new RedBlackTree();
	rbt->Insert(30);
	rbt->Insert(15);
	assert(rbt->ToPrefixString() == " B30  R15 ");
	delete rbt;
	
	rbt = new RedBlackTree();
	rbt->Insert(30);
	rbt->Insert(45);
	assert(rbt->ToPrefixString() == " B30  R45 ");	
	delete rbt;

	cout << "PASSED!" << endl << endl;
}


void TestInsertThirdNode(){
	cout << "Testing Insert Third Node..." << endl;
	RedBlackTree *rbt = new RedBlackTree();
	rbt->Insert(30);
	rbt->Insert(15);
	rbt->Insert(10); // Left Left
	//cout << "rbt: "  << rbt->ToPrefixString() << endl;
	assert(rbt->ToPrefixString() == " B15  R10  R30 ");
	delete rbt;
	
	rbt = new RedBlackTree(); 
	rbt->Insert(30);
	rbt->Insert(15);
	rbt->Insert(25); // Left Right
	assert(rbt->ToPrefixString() == " B25  R15  R30 ");
	delete rbt;
	
	rbt = new RedBlackTree();
	rbt->Insert(30);
	rbt->Insert(15);
	rbt->Insert(45); // Easy case
	assert(rbt->ToPrefixString() == " B30  R15  R45 ");
	delete rbt;
	
	// more tests go here
	// consider some symmetry!
	rbt = new RedBlackTree();

	rbt->Insert(30);
	rbt->Insert(45);
	rbt->Insert(60);

	assert(rbt->ToPrefixString() ==
		" B45  R30  R60 ");

	delete rbt;

	rbt = new RedBlackTree();

	rbt->Insert(30);
	rbt->Insert(45);
	rbt->Insert(35);

	assert(rbt->ToPrefixString() ==
		" B35  R30  R45 ");

	delete rbt;
	
	cout << "PASSED!" << endl << endl;
}

void TestInsertFourthNode()
{
    cout << "Testing Insert Fourth Node..." << endl;

    RedBlackTree rbt;

    rbt.Insert(30);
    rbt.Insert(15);
    rbt.Insert(45);
    rbt.Insert(10);

    // Parent and uncle are both red, so recoloring is required.
    assert(rbt.ToPrefixString() ==
           " B30  B15  R10  B45 ");

    cout << "PASSED!" << endl << endl;
}

void TestInsertFifthNode(){
	cout << "Testing Insert Fifth Node..." << endl;
	RedBlackTree *rbt = new RedBlackTree();
	rbt->Insert(30);
	rbt->Insert(15);
	rbt->Insert(45);
	rbt->Insert(10);
	rbt->Insert(25);
	//cout << "result: "  << rbt->ToPrefixString() << endl;
	assert(rbt->ToPrefixString() == " B30  B15  R10  R25  B45 ");
	delete rbt;
	
	cout << "PASSED!" << endl << endl;
}


void TestToStrings(){
	cout << "Testing ToString Methods..." << endl;

	RedBlackTree rbt = RedBlackTree();
	rbt.Insert(12);
	rbt.Insert(11);
	rbt.Insert(15);
	rbt.Insert(5);
	rbt.Insert(13);
	rbt.Insert(7);

	assert(rbt.ToPrefixString() == " B12  B7  R5  R11  B15  R13 ");
	assert(rbt.ToInfixString() == " R5  B7  R11  B12  R13  B15 ");
	assert(rbt.ToPostfixString() == " R5  R11  B7  R13  B15  B12 ");

	cout << "PASSED!" << endl << endl;
}

void TestInsertRandomTests(){
	cout << "Testing Random Insert Stuff..." << endl;
	cout << "\t This test passes if it doesn't crash and valgrind reports no issues" << endl;
	RedBlackTree *rbt = new RedBlackTree();
	rbt->Insert(15);
	rbt->Insert(13);
	rbt->Insert(20);
	rbt->Insert(12);
	cout << endl;
	//cout << "tree: " << rbt->ToInfixString() << endl;
	delete rbt;
	
	rbt = new RedBlackTree();
	//cout << endl << "NEW TREE" << endl;
	rbt->Insert(12);
	//cout << "tree: "  << rbt->ToInfixString() << endl;
	rbt->Insert(11);
	//cout << "tree: "  << rbt->ToInfixString() << endl;
	rbt->Insert(15);
	//cout << "tree: "  << rbt->ToInfixString() << endl;
	rbt->Insert(5);
	//cout << "tree: "  << rbt->ToInfixString() << endl;
	rbt->Insert(13);
	//cout << "tree: "  << rbt->ToInfixString() << endl;
	rbt->Insert(7);
	//cout << "tree: "  << rbt->ToInfixString() << endl;
	delete rbt;
	
	
	rbt = new RedBlackTree();
	//cout << endl << "NEW TREE" << endl;
	rbt->Insert(12);
	//cout << "tree: "  << rbt->ToPrefixString() << endl;
	rbt->Insert(10);
	//cout << "tree: "  << rbt->ToPrefixString() << endl;
	rbt->Insert(8);
	//cout << "tree: "  << rbt->ToPrefixString() << endl;
	delete rbt;
	
	cout << "PASSED!" << endl << endl;
}

void TestGetMinimumMaximum()
{
    cout << "Testing Get Minimum and Get Maximum..." << endl;

    RedBlackTree rbt;

    rbt.Insert(30);
    rbt.Insert(15);
    rbt.Insert(45);
    rbt.Insert(10);
    rbt.Insert(25);
    rbt.Insert(50);

    assert(rbt.GetMin() == 10);
    assert(rbt.GetMax() == 50);

	RedBlackTree empty;

	try
	{
		empty.GetMin();
		assert(false);
	}
	catch(const invalid_argument& e)
	{
	}

	try
	{
		empty.GetMax();
		assert(false);
	}
	catch(const invalid_argument& e)
	{
	}

    cout << "PASSED!" << endl << endl;
}

void TestCopyConstructor(){
	cout << "Testing Copy Constructor..." << endl;

	RedBlackTree rbt1 = RedBlackTree();
	rbt1.Insert(11);
	rbt1.Insert(23);
	rbt1.Insert(9);
	rbt1.Insert(52);
	rbt1.Insert(31);
	rbt1.Insert(4);

	assert(rbt1.ToPrefixString() == " B11  B9  R4  B31  R23  R52 ");

	RedBlackTree rbt2 = RedBlackTree(rbt1);

	assert(rbt2.ToPrefixString() == rbt1.ToPrefixString());

	rbt1.Insert(200);
	assert(rbt2.ToPrefixString() != rbt1.ToPrefixString());

	cout << "PASSED!" << endl << endl;
}






void TestContains(){
	cout << "Testing Contains..." << endl;

	RedBlackTree *rbt = new RedBlackTree();
	assert(rbt->Contains(6) == false);
	delete rbt;

	rbt = new RedBlackTree();
	rbt->Insert(40);
	rbt->Insert(22);
	rbt->Insert(15);
	rbt->Insert(31);
	rbt->Insert(55);
	rbt->Insert(12);
	rbt->Insert(17);
	rbt->Insert(29);
	rbt->Insert(34);
	
	assert(rbt->Contains(34));
	delete rbt;

	
	cout << "PASSED!" << endl << endl;
}



void TestDuplicate()
{
    cout << "Testing duplicate insertion..." << endl;

    RedBlackTree rbt;

    rbt.Insert(20);
    rbt.Insert(10);
    rbt.Insert(30);

    try
    {
        rbt.Insert(20);
        assert(false);
    }
    catch(const invalid_argument& e)
    {
    }

    assert(rbt.Size() == 3);

    cout << "PASSED!" << endl << endl;
}

void TestMoreContains()
{
    cout << "Testing additional Contains cases..." << endl;

    RedBlackTree rbt;

    rbt.Insert(40);
    rbt.Insert(20);
    rbt.Insert(60);
    rbt.Insert(10);
    rbt.Insert(30);

    assert(rbt.Contains(40));
    assert(rbt.Contains(10));
    assert(rbt.Contains(60));

    assert(!rbt.Contains(99));
    assert(!rbt.Contains(25));

    cout << "PASSED!" << endl << endl;
}

void TestSize()
{
    cout << "Testing Size..." << endl;

    RedBlackTree rbt;

    assert(rbt.Size() == 0);

    rbt.Insert(10);
    assert(rbt.Size() == 1);

    rbt.Insert(5);
    assert(rbt.Size() == 2);

    rbt.Insert(15);
    assert(rbt.Size() == 3);

    cout << "PASSED!" << endl << endl;
}


void TestRemoveOnlyNode()
{
    cout << "Testing remove only node..."
         << endl;

    RedBlackTree rbt;

    rbt.Insert(20);

    rbt.Remove(20);

    assert(rbt.Size() == 0);
    assert(rbt.ToPrefixString() == "");

    cout << "PASSED!" << endl << endl;
}

void TestRemoveRedLeaf()
{
    cout << "Testing remove red leaf..."
         << endl;

    RedBlackTree rbt;

    rbt.Insert(20);
    rbt.Insert(10);

    rbt.Remove(10);

    assert(rbt.ToPrefixString() ==
           " B20 ");

    assert(rbt.Size() == 1);

    cout << "PASSED!" << endl << endl;
}

void TestRemoveTwoChildren()
{
    cout << "Testing remove two children..."
         << endl;

    RedBlackTree rbt;

    rbt.Insert(20);
    rbt.Insert(10);
    rbt.Insert(30);
    rbt.Insert(25);
    rbt.Insert(40);

    rbt.Remove(30);

    assert(!rbt.Contains(30));
    assert(rbt.Contains(25));
    assert(rbt.Contains(40));

    assert(rbt.Size() == 4);

    cout << "PASSED!" << endl << endl;
}

void TestManyRemoves()
{
    cout << "Testing many removes..."
         << endl;

    RedBlackTree rbt;

    rbt.Insert(40);
    rbt.Insert(20);
    rbt.Insert(60);
    rbt.Insert(10);
    rbt.Insert(30);
    rbt.Insert(50);
    rbt.Insert(70);

    rbt.Remove(10);
    rbt.Remove(30);
    rbt.Remove(20);
    rbt.Remove(70);
    rbt.Remove(40);

    assert(rbt.Size() == 2);

    assert(rbt.Contains(50));
    assert(rbt.Contains(60));

    cout << "PASSED!" << endl << endl;
}

void TestRemoveDoubleBlack()
{
    cout << "Testing double black removal..." << endl;

    RedBlackTree rbt;

    rbt.Insert(20);
    rbt.Insert(10);
    rbt.Insert(30);
    rbt.Insert(5);

    assert(rbt.ToPrefixString() ==
           " B20  B10  R5  B30 ");

    // 30 is a black leaf. Removing it creates
    // a black-height problem that FixRemove must repair.
    rbt.Remove(30);

    assert(rbt.ToPrefixString() ==
           " B10  B5  B20 ");

    assert(rbt.Size() == 3);

    cout << "PASSED!" << endl << endl;
}

void TestRemoveOneChild()
{
    cout << "Testing remove node with one child..." << endl;

    RedBlackTree rbt;

    rbt.Insert(20);
    rbt.Insert(10);

    rbt.Remove(20);

    assert(rbt.ToPrefixString() == " B10 ");
    assert(rbt.Size() == 1);

    cout << "PASSED!" << endl << endl;
}

void TestRemoveMissingValue()
{
    cout << "Testing remove missing value..." << endl;

    RedBlackTree rbt;

    rbt.Insert(20);
    rbt.Insert(10);
    rbt.Insert(30);

    try
    {
        rbt.Remove(99);
        assert(false);
    }
    catch(const invalid_argument& e)
    {
    }

    assert(rbt.Size() == 3);

    cout << "PASSED!" << endl << endl;
}

int main(){

	
	TestSimpleConstructor();
	TestConstructor();
	
	TestInsertFirstNode();
	TestInsertSecondNode();
	TestInsertThirdNode();
	TestInsertFourthNode();
	TestInsertFifthNode();

	TestToStrings();
	TestInsertRandomTests();

	TestCopyConstructor();

	TestContains();
	TestGetMinimumMaximum();

	TestDuplicate();
	TestMoreContains();
	TestSize();
	

	TestRemoveOnlyNode();
	TestRemoveRedLeaf();
	TestRemoveTwoChildren();
	TestManyRemoves();
	TestRemoveDoubleBlack();
	TestRemoveOneChild();
	TestRemoveMissingValue();

	
	cout << "ALL TESTS PASSED!!" << endl;
	return 0;
}
