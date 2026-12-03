---
layout: default
title: Calculadora de la canasta básica
parent: Fundamentos de Programación
nav_order: 1
permalink: /programacion/canasta-basica/
---

# Calculadora de la canasta básica

<div class="pf-tags">
  <span class="pf-tag pf-tag--rojo">C</span>
  <span class="pf-tag">struct</span>
  <span class="pf-tag">Funciones</span>
  <span class="pf-tag">Validación de entradas</span>
  <span class="pf-tag">Menús interactivos</span>
</div>

| | |
|:--|:--|
| **Materia** | Fundamentos de Programación |
| **Lenguaje** | C |
| **Código fuente** | [Descargar `canasta-basica.c`]({{ '/assets/files/canasta-basica.c' | relative_url }}) |
{: .pf-ficha }

## 1) Objetivo

Un programa de consola que:

1. Pide el **ingreso mensual** del usuario y lo compara con el precio de la **canasta básica** (≈ $1,747.64).
2. Si el ingreso alcanza, muestra tres menús de productos con precios promedio de la **SEDECO CDMX**, donde el usuario elige productos y la cantidad en gramos:
   - Frutas, verduras y hortalizas (16 productos)
   - Cereales, leguminosas y derivados vegetales (10 productos)
   - Carnes y derivados animales (6 productos)
3. Descuenta cada compra del presupuesto, se detiene si un producto lo rebasa y al final muestra el **total gastado**, el **sobrante** y la **lista de productos**.

## 2) Conceptos aplicados

| Concepto | Dónde se usa |
|:--|:--|
| `typedef struct` | Estructura `Producto` (número, nombre, unidad, precio) para crear tablas con distintos tipos de dato |
| Arreglos de estructuras | Las tres tablas de precios |
| Funciones | `imprimirTabla`, `veriFloat`, `veriInt`, `rebasa`, `anadido` |
| Validación de entradas | Revisar el resultado de `scanf`, limpiar el búfer y comprobar rangos |
| Formato de salida | `printf` con anchos fijos (`%-22s`) y dos decimales (`%.2f`) para alinear la tabla |
| Variables globales de control | `presupuesto`, `gasto` y `cerrar` para terminar los menús cuando se agota el presupuesto |

## 3) Fragmentos del código

**Estructura y tabla de datos**

```c
typedef struct {
  int numero;
  const char *producto;
  const char *unidad;
  float precio;
} Producto;

Producto preciosCDA[7] = {
  {0, "Producto", "Unidad", 0.0},
  {1, "Pechuga de Pollo", "1 kg", 121.38},
  {2, "Bistec de Res", "1 kg", 229.25},
  /* ... */
};
```

**Validación de números enteros dentro de un rango**

```c
int veriInt(int min, int max) {
  int valor = 0;
  while (1) {
    while (scanf("%d", &valor) != 1) {
      printf("\nIngresa un número entero válido: ");
      while (getchar() != '\n'); // limpia el búfer
    }
    while (getchar() != '\n');
    if (valor < min || valor > max) {
      printf("\nOpción fuera de rango (%d - %d). Intenta de nuevo: ", min, max);
    } else {
      return valor;
    }
  }
}
```

**Precio proporcional a los gramos y control del presupuesto**

```c
precio = precioo * (gramos / 1000);
if (rebasa(precio) == 0) {
  presupuesto -= precio;
  gasto += precio;
  productos[x] = productoo; x++;
} else {
  cerrar = 1; // ya no alcanza: se cierran los menús
}
```

<details>
<summary>Ver la función que imprime las tablas</summary>

{% highlight c %}
void imprimirTabla(Producto tabla[], int filas) {
  printf("%-6s | %-22s | %-8s | %s\n", "Número", "Producto", "Unidad", "Precio ($)");
  for (int i = 1; i < filas; i++) {
    printf("%-6d | %-22s | %-8s | %.2f\n",
           tabla[i].numero, tabla[i].producto, tabla[i].unidad, tabla[i].precio);
  }
  printf("----------------------------------------------------\n");
}
{% endhighlight %}

</details>

## 4) Cómo compilarlo y ejecutarlo

```bash
gcc canasta-basica.c -o canasta
./canasta
```

## 5) Conclusiones

<div class="pf-pendiente">
[COMPLETAR MANUALMENTE: qué aprendiste con este proyecto y posibles mejoras]
</div>
