CXX = g++ # variabile per il compilatore
CXXFLAGS = -Wall -g #variabile per i flags di compilazione*/

#eseguibile
compito: compito.o grafo.o tipo.o
	$(CXX) $(CXXFLAGS) -o compito compito.o grafo.o tipo.o

#file oggetto
compito.o: compito.cc grafo.h tipo.h
	$(CXX) $(CXXFLAGS) -c compito.cc

grafo.o: grafo.cc grafo.h tipo.h
	$(CXX) $(CXXFLAGS) -c grafo.cc

tipo.o: tipo.cc tipo.h
	$(CXX) $(CXXFLAGS) -c tipo.cc

#clean di file oggetto ed eseguibile
clean:
	rm -f *.o compito