# Эксплуатация
## Копирование репозитория
- git clone https://github.com/FoldWind/FWE
## Запуск вики-движка
- .\build\Release\services.exe  
Исполнять команду в директории \host
## Служебные страницы
- http://localhost:8080/tools/ru/Создать%20вики
Русскоязычная служебная страница для создания вики
## Вики-страницы
- http://localhost:8080/wikies/<Язык вики>/<Название%20вики>/<Название%20вики-страницы>
Типичный путь для вики-страниц
- http://localhost:8080/wikies/<Язык вики>/<Название%20вики>/<Название%20вики>
Типичный путь для заглавных вики-страниц
# Обновление
- git pull https://github.com/FoldWind/FWE
# Обслуживание и модернизация
## Подготовка окружения
- Интегрированная среда разработки «Visual Studio 2019/2022» (Build Tools)
    - «Разработка классических приложений на C++» (MSVC build tools)
    - SDK
    - CMake tools for Windows (3.5+)
- Система автоматизации сборки программного обеспечения «CMake» (3.5+)
- Система контроля версий «Git»
## Установка менеджера пакетов «vcpkg»
- git clone https://github.com/microsoft/vcpkg.git
- cd vcpkg
- .\bootstrap-vcpkg.bat
## Установка фреймворка «Drogon»
- vcpkg install drogon:x64-windows
- vcpkg install drogon[core,ctl,sqlite3,postgres,orm]:x64-windows --recurse
## Копирование репозитория
- git clone https://github.com/FoldWind/FWE
# Эксплуатация
## Запуск вики-движка
- .\build\Release\services.exe  
Исполнять команду в директории \host
## Служебные страницы
- http://localhost:8080/tools/ru/Создать%20вики  
Русскоязычная служебная страница для создания вики
## Вики-страницы
- http://localhost:8080/wikies/<Язык вики>/<Название%20вики>/<Название%20вики-страницы>  
Типичный путь для вики-страниц
- http://localhost:8080/wikies/<Язык вики>/<Название%20вики>/<Название%20вики>  
Типичный путь для заглавных вики-страниц
# Обслуживание и модернизация
## Серверная часть
### Компиляция серверной части вики-движка
- cmake --build build --config Release
Перезапись классов  
- cmake -S . -B build
Переконфигурация
Исполнять команды в директории \host
## Утилиты
### Установка необходимых инструментов
#### Установка системы управления пакетов «MSYS2»
- https://www.msys2.org/
#### Установка набора компиляторов «GCC»
- pacman -S mingw-w64-ucrt-x86_64-gcc  
Исполнять команду в исполняемом файле «ucrt64.exe»
#### Добавление путя к набору компиляторов в переменные среды
<Путь к системе управления пакетов «MSYS2»>\ucrt64\bin
### Модернизация утилит
- gcc -finput-charset=UTF-8 -fexec-charset=CP1251 ../src/create-wiki/*.c -o create_wiki.exe  
Данная утилита предназначена для создания вики
- gcc -finput-charset=UTF-8 -fexec-charset=CP1251 ../src/create-page/*.c -o create_page.exe
Данная утилита предназначена для создания вики-страницы