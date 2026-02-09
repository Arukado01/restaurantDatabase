# Restaurant Database

Aplicación de consola en C++ para gestionar una base de datos de restaurantes con sus menús. Permite realizar operaciones CRUD (crear, leer, actualizar y eliminar) sobre registros de restaurantes, con persistencia en archivo de texto.

## Funcionalidades

- **Agregar restaurante** — registra un nuevo restaurante con ID, nombre, tipo de cocina, categoría, calificación y elementos del menú.
- **Ver restaurantes** — muestra todos los restaurantes almacenados con su información completa.
- **Ver ordenados** — lista los restaurantes ordenados por nombre, tipo de cocina o calificación.
- **Actualizar restaurante** — modifica los datos de un restaurante existente (permite dejar campos sin cambios).
- **Eliminar restaurante** — elimina un restaurante de la base de datos por su ID.
- **Guardado automático** — los cambios se persisten automáticamente en `restaurants.txt` después de cada operación de escritura.

## Estructura del proyecto

```
├── main.cpp            # Punto de entrada y menú principal
├── MenuItem.hpp/.cpp   # Clase MenuItem (nombre, precio)
├── Restaurant.hpp/.cpp # Clase Restaurant (id, nombre, cocina, categoría, rating, menú)
├── RestaurantIO.hpp/.cpp # Funciones de E/S: CRUD y persistencia en archivo
└── restaurants.txt     # Archivo de base de datos (generado automáticamente)
```

## Compilación

```bash
g++ -o restaurant_app main.cpp Restaurant.cpp MenuItem.cpp RestaurantIO.cpp
```

## Ejecución

```bash
./restaurant_app
```

### Ejemplo de uso

```
--- Restaurant Database ---
1. Add Restaurant
2. View Restaurants
3. View Sorted
4. Update Restaurant
5. Delete Restaurant
6. Save & Exit
Choice: 2

ID: 1
Name: El gran sol naciente
Cuisine: China
Category: Fine dining
Rating: 4.6 / 5.0
Menu:
  - Chop Suey  $21000.00
  - Arroz a la valenciana  $26000.00
```

## Formato del archivo de datos

Cada restaurante se almacena en una línea con campos separados por `#`:

```
ID#Nombre#Cocina#Categoría#Rating#CantItems#Item1|Precio1#Item2|Precio2#...
```

## Requisitos

- Compilador C++ compatible con C++11 o superior (g++, clang++, etc.)
