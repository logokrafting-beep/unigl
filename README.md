# unigl

Минималистичная C++17-обёртка над GLEW и GLFW для рисования 2D-примитивов
(линии, треугольники, прямоугольники) в окне OpenGL 3.3 Core.

`unigl` — часть экосистемы [uni](https://github.com/logokrafting-beep/uni "github.com/logokrafting-beep/uni")
и использует её модули `uni_log.h` и `uni_meta.h`.

## Возможности

- Окно с VSync и адаптивным ресайзом (`WINDOW_FLAG_VSYNC_ON`, `WINDOW_FLAG_ADAPTIVE_RESIZING`)
- Примитивы: `Line`, `Triangle`, `Rectangle` (через `Drawable`)
- Цвета `Color` (RGBA8), смешивание `blend(c1, c2, t)` и `blend(c1, c2)`
- Векторы `Vector2/3/4`, матрицы `Matrix2/3/4`, `Pair`
- Встроенный логгер (`uni::log`, `uni::Log`) с уровнями и фильтром
- Замер времени кадра: `window.getFrameTime()`
- Шейдеры `Shader` вешинный и фрагментный

## Требования

- Компилятор с поддержкой **C++17** (`/std:c++17` для MSVC, `-std=c++17` для GCC/Clang)
- **GLEW** и **GLFW3**
- OpenGL 3.3 Core (драйвер видеокарты)

> **Проверено на:** Windows 10/11 (MSVC 2022).
> Другие конфигурации не тестировались.

## Установка

### Вариант 1: готовая сборка (DLL, Windows x64)

В репозитории лежит собранная библиотека `unigl.dll` (MSVC 2022, OpenGL 3.3 Core).

1. Скопируйте `unigl.dll` в папку с вашим `.exe`.
2. Подключите заголовки `unigl.h`, `uni_log.h`, `uni_meta.h`.
3. Слинкуйте с `unigl.lib` и с `glew32.lib`, `glfw3.lib`, `opengl32.lib`.
4. Убедитесь, что `glew32.dll` и `glfw3.dll` тоже лежат рядом с `.exe`.

> **Важно:** `unigl.h` содержит только `inline`-функции и шаблоны, поэтому
> символы из `unigl.dll` не экспортируются. На практике код подключается
> по заголовкам, а `unigl.dll` нужен только если вы добавили в него
> не-inline реализации (например, `Window::update`, `Window::draw`).
> Если `.dll` ничего не экспортирует — используйте вариант 2.

### Вариант 2: вручную (заголовки)

Скопируйте в свой проект:

```
unigl.h
uni_log.h
uni_meta.h
VertexShader.vert
FragmentShader.frag
```

и слинкуйте с `glew32`, `glfw3`, `opengl32` (Windows) или `-lGLEW -lglfw -lGL` (Linux).

## Быстрый старт

```cpp
#include "unigl.h"

int main() {
    uni::setLogLevel(uni::LOG_ALL);
    const int W = 1280, H = 720;

    unigl::Window window(W, H, "UNIGL",
        unigl::WINDOW_FLAG_VSYNC_ON | unigl::WINDOW_FLAG_ADAPTIVE_RESIZING);

    unigl::Rectangle rec(unigl::Vector2<float>{ 100.0f, 100.0f },
                         200, 400, unigl::colors::RED);

    while (!window.shouldClose()) {
        window.update();

        rec.v0.x += 60 * window.getFrameTime();

        window.clear(unigl::colors::GRAY);
        window.draw(rec);
        window.display();
    }

    window.close();
    return 0;
}
```

Шейдеры `VertexShader.vert` и `FragmentShader.frag` должны лежать в рабочей
директории запуска. Их также можно передать как строки в `unigl::createProgram(vsSrc, fsSrc)`.

## API-обзор

| Сущность | Назначение |
|---|---|
| `unigl::Window(w, h, title, flags)` | Создание окна и GL-контекста |
| `window.update()` | Начало кадра, обработка событий, расчёт `frameTime` |
| `window.clear(color)` | Очистка буфера |
| `window.draw(drawable)` | Отрисовка примитива |
| `window.display()` | Показ кадра (swap buffers) |
| `window.shouldClose()` | Флаг закрытия окна |
| `unigl::Vector2/3/4<T>` | Алгебраические векторы |
| `unigl::Color{r,g,b,a}` | RGBA8-цвет |
| `unigl::blend(c1, c2, t)` | Линейное смешивание цветов |
| `unigl::Shader("Vs.vert", "Fs.frag")`| Инициализация шейдера|

## Логирование

```cpp
uni::setLogLevel(uni::LOG_INFO);      // отсекать DEBUG и ниже
uni::log(uni::LOG_INFO, "x = ", 5);   // стриминговые аргументы
uni::Log("[IMAGE]", " : saved");      // легаси-формат
```

Макрос `UNI_NO_LOG=1` на этапе компиляции убирает весь вывод (кроме `LOG_FAIL`,
который по-прежнему бросает `std::runtime_error`).

> **Внимание:** raylib определяет глобальные `LOG_INFO` / `LOG_WARNING`, поэтому
> в TU с raylib не пишите `using namespace uni;` — используйте `uni::LOG_*`
> или `::LOG_WARNING` явно.

## Структура репозитория

```
Headers
|---unigl.h              — публичный API (окно, примитивы, математика)
|---uni_log.h            — логгер
|---uni_meta.h           — версия и переключатели (UNI_NO_LOG и др.)
|
Lib
|---unigl.dll            — собранная библиотека (Windows x64, MSVC 2022)
|---unigl.lib            — импорт-библиотека для MSVC
|---LICENSE              — MIT
|
Шейдеры
|---VertexShader.vert    — вершинный шейдер (NDC из пикселей)
|---FragmentShader.frag  — фрагментный шейдер (uColor)
|---Test.frag            — тестовый фрагментный шейдер
```

## Известные проблемы

- Перегрузка `uni::Log(uni::LogType, const char*)` не компилируется при `UNI_NO_LOG=1`
  (использует несуществующий параметр `tag`). До исправления используйте
  `uni::log(uni::LOG_INFO, "...")` вместо `uni::Log(uni\::LOG_INFO, "...").
- `Vector2::operator+=` и аналогичные возвращают `this` (указатель), а объявлены
  как `Vector2<T>`. В текущем виде не компилируются — используйте `normalize()`
  и ручное присваивание полей.

## Лицензия

MIT — см. [LICENSE](LICENSE).