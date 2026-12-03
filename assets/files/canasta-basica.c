//declaración de librerías
#include <stdio.h>
#include <string.h>
//declaración de variables globales
const char *productos[100]; 
float ingresoMes = 0.0, gasto = 0.0, presupuesto = 0, gramos = 0, precio=0;
int opvalida = 1, x = 0, cerrar=0;
//uso de una estructura para poder crear tablas bidimensionales con distintos tipos de variables, la estructura se llama "Producto"
typedef struct {
  int numero;
  const char *producto;
  const char *unidad;
  float precio;
} Producto;
// las tablas en sí con el tipo de estructura Producto, esta es de (Frutas, verduras y hortalizas)
Producto preciosFVH[17] = {
  {0, "Producto", "Unidad", 0.0},
  {1, "Limón con semilla", "1 kg", 38.61},
  {2, "Manzana Golden", "1 kg", 61.61},
  {3, "Melón Chino", "1 kg", 36.86},
  {4, "Naranja", "1 kg", 32.75},
  {5, "Papaya Maradol", "1 kg", 30.98},
  {6, "Plátano Tabasco", "1 kg", 28.61},
  {7, "Aguacate Hass", "1 kg", 68.10},
  {8, "Tomate Verde", "1 kg", 23.81},
  {9, "Zanahoria", "1 kg", 20.85},
  {10, "Calabacita Italiana", "1 kg", 24.86},
  {11, "Cebolla Blanca", "1 kg", 32.84},
  {12, "Chayote sin Espinas", "1 kg", 22.85},
  {13, "Chile Serrano", "1 kg", 63.48},
  {14, "Jitomate Saladet", "1 kg", 26.73},
  {15, "Espinacas (Manojo)", "~200 g", 17.43},
  {16, "Nopales", "1 kg", 20.23}
};
//tabla de cereales, leguminosas y derivados vegetales
Producto preciosCLDV[11] = {
  {0, "Producto", "Unidad", 0.0},
  {1, "Aceite Mixto", "1 L", 45.73},
  {2, "Azúcar Morena", "1 kg", 25.13},
  {3, "Avena", "1 kg", 36.63},
  {4, "Arroz Morelos", "1 kg", 38.50},
  {5, "Papa", "1 kg", 39.10},
  {6, "Frijol Negro", "1 kg", 38.58},
  {7, "Lenteja", "1 kg", 48.03},
  {8, "Harina de Trigo", "1 kg", 22.74},
  {9, "Cacahuate", "1 kg", 129.63},
  {10, "Tortillas de Maíz", "1 kg", 21.07}
};
//tabla de carne y derivados animales
Producto preciosCDA[7] = {
  {0, "Producto", "Unidad", 0.0},
  {1, "Pechuga de Pollo", "1 kg", 121.38},
  {2, "Bistec de Res", "1 kg", 229.25},
  {3, "Espaldilla de Cerdo", "1 kg", 145.90},
  {4, "Mojarra", "1 kg", 108.88},
  {5, "Huevo Blanco", "1 kg", 40.00},
  {6, "Leche Entera", "1 L", 28.83}
};
//función para imprimir las tablas
void imprimirTabla(Producto tabla[], int filas) {
  printf("%-6s | %-22s | %-8s | %s\n", "Número", "Producto", "Unidad", "Precio ($)"); //imprime los encabezados
  for (int i = 1; i < filas; i++) { //imprime los datos
    //cabe aclarar que los -6, -22, -8 son para alinear los datos de la tabla: el signo menos '-' es para que se alineen a la izquierda, y el numero para el espacio que ocupan. el .2f es para que solo muestre 2 valores decimales de la variable
    printf("%-6d | %-22s | %-8s | %.2f\n", tabla[i].numero, tabla[i].producto, tabla[i].unidad, tabla[i].precio);
  }
  printf("----------------------------------------------------\n"); //marca la terminación de la tabla
}
//función para validar las entradas tipo float
float veriFloat() {
  //valor que tomará
  float valor = 0.0;
  while (1) {
    //mienras el escaneo no sea positivo
    while (scanf("%f", &valor) != 1) {
      //pedir nuevo valor
      printf("\nIngresa un valor numérico válido: ");
      //limpiando buffer hasta el salto de línea
      while (getchar() != '\n');
    }
    while (getchar() != '\n'); // limpia el salto de línea restante
    if (valor <= 0) { //validar que no sea menor o igual a 0
      printf("\nEl número no puede ser menor o igual a 0. Intenta de nuevo: ");
    } else {
      return valor; //si no lo es, regresa el valor
    }
  }
}
//validar las entradas tipo int con un rango, para que no haya opciones inválidas
int veriInt(int min, int max) {
  //variable a tomar
  int valor = 0;
  while (1) {
    //mientras el escaneo no sea positivo
    while (scanf("%d", &valor) != 1) {
      //pedir el valor nuevamente
      printf("\nIngresa un número entero válido: ");
      while (getchar() != '\n'); //limpiando buffer
    }
    while (getchar() != '\n'); //de nuevo
    if (valor < min || valor > max) { //validar el rango
      printf("\nOpción fuera de rango (%d - %d). Intenta de nuevo: ", min, max);
    } else {
      return valor; //si está en el rango, regresa el valor
    }
  }
}
//función para ver si rebasa el presupuesto
int rebasa(float precioo){
  if (precioo > presupuesto) {
    printf("\nEl producto ($%.2f) rebasa tu presupuesto restante ($%.2f). Terminando programa...\n",
	   precioo, presupuesto);
    opvalida = 0;
    return 1; //si rebasa, regresa uno
  } return 0; //si no, regresa cero
}
//función para imprimir el producto añadido, su valor, y restar el presupuesto
void anadido(int  numeroo, const char *productoo, float precioo){
  //encabezado para distinguir una sección de otra, y ver la cantidad deseada
  printf("\n--------------- Antes de añadir ---------------\nIngresa la cantidad en gramos que deseas comprar: ");
  gramos=veriFloat(); precio=0; //pide la cantidad de gramos, e inicializa en cero el precio para por si se hizo ya antes
  precio=precioo*(gramos/1000); //hace la división para obtener el precio del producto, y sacar su valor en función de la cantidad que pidió
  if(rebasa(precio)==0){ //si no rebasa el presupuesto, le descuenta el precio y lo suma al gasto
    presupuesto -= precio;
    gasto += precio;
    printf("Producto añadido: %d | %s | $%.2f\n", numeroo, productoo, precio); //imprime lo que añadiste
    productos[x]=productoo; x++; //lo añade a la lista de lo que has pedido
    printf("Presupuesto restante: $%.2f\n", presupuesto);
  }else{
    cerrar=1; //si rebasa el presupuesto, pide a la variable global cerrar que sea uno, para que se cierre el ciclo del main, en el menú, pues el presupuesto ya no alcanza
    return;
  }
}
//cuerpo
int main() {
  //declaración de variables
  float precioCanasta = 1747.64;
  int eleccion, continuar, permiso=0;
  //intrpducción a las funciones del programa y nota de la autoría
  printf("Hola\nEste programa fue creado por Cristian Kaled Rodríguez Carrillo\n\nPresiona 'Enter' para continuar"); while(getchar()!='\n');  //este y otras líneas similares, sirven de pausa para que el usuario no se pierda en la lectura
  printf("\nEn este programa podrás ver si tus ingresos mensuales son justos, comparándolos con el precio de la canasta básica; asimismo, podrás checar para cuánto te alcanza.\n\nPresiona 'Enter' para continuar"); while(getchar()!='\n');
  //pide el ingreso mensual
  printf("¿Cuál es tu ingreso mensual? ");
  ingresoMes = veriFloat(); //lee y valida

  printf("\nConsideremos que la canasta básica (≈$1747.64) incluye 3 grandes grupos: frutas, verduras y hortalizas (16); cereales, leguminosas y derivados vegetales (10); y por último, carnes y derivados animales (6).\n(Esta canasta no incluye más que productos alimenticios)\n");
  //informa de si te alcanza o no
  if (ingresoMes < precioCanasta) {
    printf("\nLamentablemente, tus ingresos son insuficientes para la canasta básica.\n");
  } else {
    printf("\nPuedes comprar la canasta básica, entonces, a continuación se desplegará un menú donde podrás añadir productos para ver qué podrías comprar.\nPresiona 'Enter' para continuar"); while(getchar()!='\n');
    permiso =1; //si te alcanza, te da permiso de continuar al programa, por defecto viene que no puedes
  }
  if(permiso==1){ //valida el permiso anterior
    printf("\nAhora podrás ver para qué tanto y de qué te alcanza. Escoge una de las opciones de cada menú (el precio mostrado es un promedio de los evaluados según la SEDECO CDMX):\n");
    presupuesto = ingresoMes; //da valor a la variable presupuesto

    //primer menú
    while (opvalida) {
      printf("\nLos precios de las frutas, verduras y hortalizas son:\n");
      imprimirTabla(preciosFVH, 17); //imprime el menú con la función, dándole el nombre de la tabla y el valor de las filas
      printf("Escribe el número de producto (1-16): ");
      eleccion = veriInt(1, 16); //leer y validar el número de producto con el rango
      //función que te dice qué añadiste, le envía los datos necesarios
      anadido(preciosFVH[eleccion].numero, preciosFVH[eleccion].producto, preciosFVH[eleccion].precio);
      //revisa la variable global que está dada por la función añadido informada por la de rebasa, lo mismo para los siguientes menús con esta línea
      if(cerrar==1) break;
      //separación y elección de siguiente menú, para este y los demás
      printf("\n--------------- ¿Pasar al siguiente? ---------------");
      printf("\n¿Deseas pasar ya al siguiente menú?\n 1. Sí\n 0. No (agregar otro de esta lista)\nOpción: ");
      continuar = veriInt(0, 1); //leer y validar el número de producto con el rango
      if (continuar == 1) break;
    }

    //menú dos
    while (opvalida) {
      printf("\nLos precios de los cereales, leguminosas y derivados vegetales son:\n");
      imprimirTabla(preciosCLDV, 11); //imprime el menú con la función, dándole el nombre de la tabla y el valor de las filas
      printf("Escribe el número de producto (1-10): ");
      eleccion = veriInt(1, 10); //leer y validar el número de producto con el rango
      //función que te dice qué añadiste, le envía los datos necesarios
      anadido(preciosCLDV[eleccion].numero, preciosCLDV[eleccion].producto, preciosCLDV[eleccion].precio);

      if(cerrar==1) break;
        
      printf("\n--------------- ¿Pasar al siguiente? ---------------");
      printf("\n¿Deseas pasar ya al siguiente menú?\n 1. Sí\n 0. No (agregar otro de esta lista)\nOpción: ");
      continuar = veriInt(0, 1); //leer y validar el número de producto con el rango
      if (continuar == 1) break;
    }

    //menú tres
    while (opvalida) {
      printf("\nY por último, los precios de las carnes y derivados animales son:\n");
      imprimirTabla(preciosCDA, 7); //imprime el menú con la función, dándole el nombre de la tabla y el valor de las filas
      printf("Escribe el número de producto (1-6): ");
      eleccion = veriInt(1, 6); //leer y validar el número de producto con el rango
      //función que te dice qué añadiste, le envía los datos necesarios
      anadido(preciosCDA[eleccion].numero, preciosCDA[eleccion].producto, preciosCDA[eleccion].precio);

      if(cerrar==1) break;

      printf("\n--------------- ¿Pasar al siguiente? ---------------");
      printf("\n¿Deseas finalizar la selección?\n 1. Sí\n 0. No (agregar otro de esta lista)\nOpción: ");
      continuar = veriInt(0, 1); //leer y validar el número de producto con el rango
      if (continuar == 1) break;
    }
    //una vez que haya terminado de hacer su lista, imprime el separador y dice cúanto gastas, cuánto sobra, y lo que adquiriste
    printf("\n--------------- Resultados ---------------");
    printf("\nHas gastado $%.2f (te sobran $%.2f), es lo que aproximadamente te costaría comprar lo que has escogido.\n", gasto, presupuesto);
    printf("\nAdquiriste los siguientes productos:\n");
    for(int i = 0; i<x ;i++){
      printf("\nProducto %d: %s", i+1, productos[i]);
    }
  } printf("\n");
  return 0;
}
