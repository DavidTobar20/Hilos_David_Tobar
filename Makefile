##########################################
# Pontificia Universidad Javeriana
# Autor: David Tobar Artunduaga
# Fecha: 30/10/2025
# Materia: Sistemas Operativos
# Descripción: Automatización para la compilación de programas para Posix
##########################################

GCC = gcc
FLAGS = -lpthread
MODULO =

PROGRAMAS = labPthread01_Tobar labPthread02_Tobar labPthread03_Tobar labPthread04_Tobar labPthread05_Tobar labPthread06_Tobar labPthread07_Tobar labPthread08_Tobar

labPthread01_Tobar:
	$(GCC) $@.c -o $@ $(FLAGS)
labPthread02_Tobar:
	$(GCC) $@.c -o $@ $(FLAGS)
labPthread03_Tobar:
	$(GCC) $@.c -o $@ $(FLAGS)
labPthread04_Tobar:
	$(GCC) $@.c -o $@ $(FLAGS)
labPthread05_Tobar:
	$(GCC) $@.c -o $@ $(FLAGS)
labPthread06_Tobar:
	$(GCC) $@.c -o $@ $(FLAGS)
labPthread07_Tobar:
	$(GCC) $@.c -o $@ $(FLAGS)
labPthread08_Tobar:
	$(GCC) $@.c -o $@ $(FLAGS)
clean:
	$(RM) $(PROGRAMAS)
