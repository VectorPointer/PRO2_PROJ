OPCIONS = -D_JUDGE_ -D_GLIBCXX_DEBUG -O2 -Wall -Wextra -Werror -Wno-sign-compare -std=c++11 -fno-extended-identifiers

program.exe: Barco.o Ciudad.o CjtProductos.o Cuenca.o program.o
	g++ -o program.exe Barco.o Ciudad.o CjtProductos.o Cuenca.o program.o $(OPCIONS)

Barco.o: Barco.cc Barco.hh CjtProductos.hh
	g++ -c Barco.cc $(OPCIONS)

Ciudad.o: Ciudad.cc Ciudad.hh CjtProductos.hh
	g++ -c Ciudad.cc $(OPCIONS)

CjtProductos.o: CjtProductos.cc CjtProductos.hh
	g++ -c CjtProductos.cc $(OPCIONS)

Cuenca.o: Cuenca.cc Barco.hh Ciudad.hh CjtProductos.hh
	g++ -c Cuenca.cc $(OPCIONS)

program.o: Cuenca.o
	g++ -c program.cc $(OPCIONS)

clean:
	rm -f *.o
	rm -f program.exe

practica.tar: Barco.cc Barco.hh Ciudad.cc Ciudad.hh CjtProductos.cc CjtProductos.hh Cuenca.cc Cuenca.hh program.cc Makefile
	tar -cvf practica.tar Barco.cc Barco.hh Ciudad.cc Ciudad.hh CjtProductos.cc CjtProductos.hh Cuenca.cc Cuenca.hh program.cc Makefile