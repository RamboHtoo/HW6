all: rbt-tests

rbt-tests:
	g++ -Wall -O3 -g RedBlackTree.cpp RedBlackTreeTests.cpp -o rbt-tests

first-step:
	g++ -Wall -O3 -g RedBlackTree.cpp RedBlackTreeTestsFirstStep.cpp -o first-step

speed-test:
	g++ -Wall -O3 -g RedBlackTree.cpp SpeedTest.cpp -o speed-test

check-point-test:
	g++ -Wall -O3 -g RedBlackTree.cpp RemoveCheckpointTests.cpp -o check-point-test

clean:
	rm -f first-step rbt-tests speed-test check-point-test