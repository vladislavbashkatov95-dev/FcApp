# Плавное вращение фигур в Tetris - Анализ и Рекомендации

## Текущая реализация

### Обнаруженные проблемы:

1. **Неправильное вычисление целевого угла** (строка 425 в `FcTetris.h`):
   ```c
   targetAngle = game->mCurrentPiece.currentAngle * (float)(M_PI / 2.0);
   ```
   Эта строка использует текущий угол как множитель, что приводит к неправильному вычислению.

2. **Отсутствие накопления вращения**:
   - При каждом вращении угол пересчитывается как `rotation * (M_PI / 2.0)`
   - Это вызывает скачок при переходе от 360° к 0°

3. **Отсутствие коррекции кратчайшего пути**:
   - Нет учета, что углы - циклическая величина (360° = 0°)
   - При вращении от 315° к 45° анимация идет через 360°, а не кратчайшим путем

## Рекомендуемое исправление

### 1. Добавить функцию нормализации угла:
```c
FCDEF float Tetris_normalizeAngle(float angle) {
    // Нормализует угол к диапазону [0, 2*PI)
    while (angle < 0.0f) angle += 2.0f * (float)M_PI;
    while (angle >= 2.0f * (float)M_PI) angle -= 2.0f * (float)M_PI;
    return angle;
}
```

### 2. Добавить функцию кратчайшего пути вращения:
```c
FCDEF float Tetris_shortestAngle(float startAngle, float endAngle) {
    // Вычисляет кратчайший путь вращения
    float diff = endAngle - startAngle;
    while (diff < -M_PI) diff += 2.0f * (float)M_PI;
    while (diff > M_PI) diff -= 2.0f * (float)M_PI;
    return diff;
}
```

### 3. Исправить функцию Tetris_rotatePiece:
```c
// Вместо:
// targetAngle = game->mCurrentPiece.currentAngle * (float)(M_PI / 2.0);

// Использовать:
float fullRotations = floorf(piece->currentAngle / (2.0f * (float)M_PI));
targetAngle = fullRotations * 2.0f * (float)M_PI + (game->mCurrentPiece.rotation * (float)(M_PI / 2.0f));
```

### 4. Исправить функцию Tetris_updateAnimation:
```c
// Вместо:
piece->currentAngle = piece->animation.startAngle + (piece->animation.endAngle - piece->animation.startAngle) * easedT;

// Использовать:
float angleDiff = Tetris_shortestAngle(piece->animation.startAngle, piece->animation.endAngle);
piece->currentAngle = piece->animation.startAngle + angleDiff * easedT;
```

### 5. Исправить обновление угла после завершения анимации:
```c
// Вместо:
// piece->currentAngle = piece->rotation * (float)(M_PI / 2.0);

// Использовать:
float fullRotations = floorf(piece->currentAngle / (2.0f * (float)M_PI));
piece->currentAngle = fullRotations * 2.0f * (float)M_PI + (piece->rotation * (float)(M_PI / 2.0f));
```

## Ожидаемый результат

После применения исправлений:
- Фигуры будут вращаться плавно в одну сторону
- Никаких скачков при переходе через 0°/360°
- Вращение всегда будет идти кратчайшим путем
- Угол вращения будет непрерывно увеличиваться

## Дополнительные улучшения

1. Добавить проверку на переполнение угла (если вращение продолжается долго)
2. Рассмотреть использование кватернионов для более сложных вращений
3. Добавить визуализацию оси вращения для отладки
