OPCIONS = -D_JUDGE_ -D_GLIBCXX_DEBUG -O2 -Wall -Wextra -Werror -Wno-sign-compare -std=c++11 -fno-extended-identifiers

program.o: Barco.o Ciudad.o CjtProductos.o Cuenca.o BinTree.o
	g++ -o program.exe *.o 

Barco.o: Barco.cc Barco.hh
	g++ -c Barco.cc $(OPCIONS) 

Ciudad.o: Ciudad.cc Ciudad.hh CjtProductos.hh
	g++ -c Ciudad.cc $(OPCIONS) 

CjtProductos.o: CjtProductos.cc CjtProductos.hh
	g++ -c CjtProductos.cc $(OPCIONS) 

Cuenca.o: Cuenca.cc Barco.hh Ciudad.hh CjtProductos.hh BinTree.hh
	g++ -c Cuenca.cc $(OPCIONS) 

clean:
	rm -f *.o
	rm -f *.exe
