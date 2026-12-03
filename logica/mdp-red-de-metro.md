---
layout: default
title: "MDP: rutas en la Red de Metro"
parent: Lógica Matemática y Matemáticas Discretas
nav_order: 1
permalink: /logica/mdp-red-de-metro/
---

# MDP: rutas en la Red de Metro

<div class="pf-tags">
  <span class="pf-tag">Python</span>
  <span class="pf-tag">NetworkX</span>
  <span class="pf-tag">pandas</span>
  <span class="pf-tag">Matplotlib</span>
  <span class="pf-tag pf-tag--rojo">Proceso de Decisión de Markov</span>
  <span class="pf-tag pf-tag--rojo">Iteración de valores</span>
</div>

| | |
|:--|:--|
| **Materia** | Lógica Matemática y Matemáticas Discretas |
| **Notebook** | [Descargar `MDP_Red_de_Metro.ipynb`]({{ '/assets/files/MDP_Red_de_Metro.ipynb' | relative_url }}) |
| **Datos usados** | `metro.xlsx` (distancias entre estaciones) y `afluencia.xlsx` (afluencia por estación) |
{: .pf-ficha }

## 1) Objetivo

Modelar el traslado entre dos estaciones del Metro CDMX como un **Proceso de Decisión de Markov (MDP)**. En cada estación, la "acción" es elegir a qué estación vecina avanzar, y el modelo calcula una **política óptima**: la mejor estación siguiente desde cualquier punto de la red hasta el destino.

## 2) Modelo

| Elemento del MDP | En el proyecto |
|:--|:--|
| **Estados** | Estaciones de las líneas 1–9, A, B y 12 |
| **Acciones** | Moverse a una estación vecina |
| **Recompensa** | `−distancia / 2206` (la distancia del tramo, normalizada y en negativo para castigar los recorridos largos) |
| **Valor del destino** | `V[destino] = 100` |
| **Factor de descuento** | `γ = 0.99` |
| **Criterio de convergencia** | `ε = 0.00001` |

El notebook tiene **dos versiones**:

1. **Determinista:** cada movimiento siempre tiene éxito (probabilidad de transición = 1).
2. **Estocástica:** la probabilidad de avanzar depende de la **afluencia** de cada estación. Con la afluencia se estima una tasa de llegada `λ`, de ella un tiempo de espera, y la probabilidad de transición es `1 / t_espera`. Si el movimiento falla, el pasajero se queda en la misma estación.

## 3) Iteración de valores (versión estocástica)

```python
gamma = 0.99
epsilon = 0.00001

def mdp(G, destino):
    V = {estacion: 0 for estacion in G.nodes()}
    V[destino] = 100
    while True:
        delta = 0
        for estacion in G.nodes():
            if estacion == destino:
                continue
            valor_actual = V[estacion]
            valores_esperados = []
            for vecino in G.neighbors(estacion):
                recompensa = G[estacion][vecino]['recompensa']
                probabilidad = G.nodes[estacion]['transicion']
                valor_exito = recompensa + gamma * V[vecino]
                valor_fracaso = 0 + gamma * valor_actual
                valores_esperados.append(
                    probabilidad * valor_exito + (1 - probabilidad) * valor_fracaso
                )
            if valores_esperados:
                V[estacion] = max(valores_esperados)
            delta = max(delta, abs(valor_actual - V[estacion]))
        if delta < epsilon:
            break
    # ... después se obtiene la política: para cada estación, el vecino con mayor valor
```

<details>
<summary>Cálculo de la probabilidad de transición a partir de la afluencia</summary>

{% highlight python %}
df_afluencia = pd.read_excel('/content/afluencia.xlsx')
for index, row in df_afluencia.iterrows():
    estacion = row['Estación']
    afluencia = row['Afluencia']
    if estacion in G:
        lambda_s = afluencia * 5.3 / (312 * 6000)
        t_espera = 2 * (1 + 1.5 * (lambda_s / 20) ** 2)
        G.nodes[estacion]['transicion'] = 1 / t_espera
{% endhighlight %}

</details>

## 4) Resultados

Ruta calculada de **Tacubaya** a **Martín Carrera** (las dos versiones dieron la misma ruta):

<ul class="pf-ruta">
  <li>Tacubaya</li><li>Patriotismo</li><li>Chilpancingo</li><li>Centro Médico</li><li>Lázaro Cárdenas</li><li>Chabacano</li><li>Jamaica</li><li>Fray Servando</li><li>Candelaria</li><li>Morelos</li><li>Canal del Norte</li><li>Consulado</li><li>Bondojito</li><li>Talismán</li><li>Martín Carrera</li>
</ul>

<figure class="pf-figura">
  <img src="{{ '/assets/img/logica/mdp-deterministico.png' | relative_url }}" alt="Grafo del Metro CDMX con el valor esperado de cada estación, versión determinista" loading="lazy">
  <figcaption><strong>Figura 1.</strong> Valores esperados del MDP, versión determinista (destino: Martín Carrera = 100). Las aristas tienen el color oficial de cada línea.</figcaption>
</figure>

<figure class="pf-figura">
  <img src="{{ '/assets/img/logica/mdp-estocastico.png' | relative_url }}" alt="Grafo del Metro CDMX con el valor esperado de cada estación, versión con afluencia" loading="lazy">
  <figcaption><strong>Figura 2.</strong> Valores esperados del MDP, versión estocástica con probabilidades de transición calculadas a partir de la afluencia.</figcaption>
</figure>

## 5) Conclusiones

<div class="pf-pendiente">
[COMPLETAR MANUALMENTE: conclusiones propias (por ejemplo, la diferencia entre la versión determinista y la estocástica)]
</div>
