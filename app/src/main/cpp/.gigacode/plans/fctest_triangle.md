# План оптимизации fctest_triangle.h

## Задача
Сократить код в `fctest_triangle.h`, используя функции библиотеки FcMath.h для работы с матрицами.

## Текущие проблемы
1. Ручная реализация ортографической проекции (8 строк кода)
2. Ручное умножение матриц (6 строк кода)
3. Избыточные переменные для матриц

## План оптимизации

### 1. Использовать FcMatrix4x4f_ortho()
Заменить ручную инициализацию матрицы проекции на:
```c
FcMatrix4x4f_t projection = FcMatrix4x4f_ortho(-1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f);
```

### 2. Использовать FcMatrix4x4f_identity()
Для матрицы вида использовать:
```c
FcMatrix4x4f_t view = FcMatrix4x4f_identity();
```

### 3. Использовать FcMatrix4x4f_rotation()
Для матрицы модели с вращением:
```c
FcVec3f_t axis = FcVec3f(0, 0, 1);
FcMatrix4x4f_t model = FcMatrix4x4f_rotation(angle, axis);
```

### 4. Использовать FcMatrix4x4f_multiply_mm()
Для умножения матриц:
```c
FcMatrix4x4f_t mvp = FcMatrix4x4f_multiply_mm(&projection, &view);
mvp = FcMatrix4x4f_multiply_mm(&mvp, &model);
```

## Ожидаемый результат
Сокращение кода примерно на 20 строк за счет использования функций библиотеки.
