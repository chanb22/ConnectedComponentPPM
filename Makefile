findcomp: ConnectedComponent.o PGMimageProcessor.o findcomp.o
	g++ ConnectedComponent.o PGMimageProcessor.o findcomp.o -o findcomp -std=c++14

ConnectedComponent.o: ConnectedComponent.cpp
	g++ -c ConnectedComponent.cpp -o ConnectedComponent.o -std=c++14

PGMimageProcessor.o: PGMimageProcessor.cpp
	g++ -c PGMimageProcessor.cpp -o PGMimageProcessor.o -std=c++14

findcomp.o: findcomp.cpp
	g++ -c findcomp.cpp -o findcomp.o -std=c++14

clean:
	rm *.o findcomp
