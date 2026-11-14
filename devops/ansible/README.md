# Ansible: локальная настройка Debian/Ubuntu

**Исходник:** предоставленный `ansible.7z` (а не предыдущий присланный вариант).
Запускать из каталога `ansible/` от **обычного пользователя**: localhost, без SSH.

## Структура

```text
ansible/
├── ansible.cfg
├── inventory.ini
├── group_vars/development.yml       # все настраиваемые версии и параметры
├── playbooks/
│   ├── site.yml                     # base + cpp + vcpkg
│   ├── base.yml                     # только базовые пакеты
│   ├── cpp.yml                      # GCC + CMake
│   ├── vcpkg.yml                    # vcpkg + выбранные библиотеки
│   ├── passwordless_sudo.yml        # отдельное изменение политики sudo
│   └── gcc_cleanup.yml             # отдельное удаление прежних GCC
└── roles/
    ├── preflight/tasks/main.yml    # единственная проверка семейства ОС
    ├── base/
    ├── cpp/
    │   ├── tasks/main.yml
    │   ├── tasks/cleanup.yml
    │   ├── defaults/main.yml
    │   └── vars/main.yml
    ├── passwordless_sudo/tasks/main.yml
    └── vcpkg/tasks/
        ├── main.yml
        └── libraries/{freetype,glfw,glm,gtest,vulkan}.yml
```

## Запуск

На Debian/Ubuntu нужны `ansible` и `python3`:

```bash
sudo apt update
sudo apt install -y ansible python3
```

`inventory.ini` сохраняет настройку `/usr/bin/sudo.ws` из твоего архива (обход несовместимости некоторых Ansible с `sudo-rs`). На машинах без `sudo.ws` потребуется настроить исполняемый sudo.

```bash
ansible-playbook playbooks/site.yml -K       # всё, кроме passwordless_sudo и gcc_cleanup
ansible-playbook playbooks/base.yml -K       # только базовые пакеты
ansible-playbook playbooks/cpp.yml -K        # GCC / CMake
ansible-playbook playbooks/vcpkg.yml -K      # vcpkg / библиотеки
```

Пароль `sudo` нужен исключительно для задач установки системных пакетов, системной установки GCC, глобальных симлинков и sudoers. Скачивание/сборка GCC и работа vcpkg идут без root. Все playbook имеют `become: false`.

## GCC: сборка, установка, переключение и очистка

Настройка в `group_vars/development.yml`:

```yaml
gcc_version: "16.2.0"
gcc_build_jobs: 8
```

**Один временный каталог для всех промежуточных файлов:** `~/.gcc-build-16.2.0/`. Внутри него: tar.xz, исходники и `build/`. Сборка выполняется от пользователя. `make install` с `sudo` устанавливает готовый GCC **системно**, в `/usr/local/gcc-16.2.0`.

**Активация:** `/usr/local/bin/gcc`, `g++`, `cc`, `c++` становятся симлинками на установленную версию (последние два важны для CMake). При обычном PATH Debian/Ubuntu `/usr/local/bin` стоит раньше `/usr/bin`. Пакетные `/usr/bin/gcc`, `/usr/bin/g++` и системные `cc`/`c++` не удаляются и не изменяются. Успех активации проверяется; на нестандартном PATH задача выдаст ошибку.

**Очистка:** только после успешной установки и проверки активных путей удаляется `~/.gcc-build-16.2.0/`. Если сборка не удалась, временные файлы остаются для диагностики. При повторном запуске установленный GCC не собирается заново.

Отдельная команда **удаления предыдущих GCC, установленных ЭТИМ проектом**:

```bash
ansible-playbook playbooks/gcc_cleanup.yml -K
```

Она удалит только прежние `/usr/local/gcc-X.Y.Z` с маркером `.ansible-managed-gcc`, не тронет текущую `gcc_version`, активный компилятор и пакетный GCC системы. Установка из старого проекта в `~/gcc-16.2.0` или `/root/gcc-16.2.0` автоматически **не удаляется**, чтобы не затронуть пользовательские данные.

**Важно:** отказ от удаления системного GCC — намеренный. Системные инструменты/зависимости Ubuntu могут требовать его пакеты. Для обычных команд `gcc` и `g++` уже используется выбранная новая версия.

Проверка:

```bash
command -v gcc g++
gcc --version
g++ --version
readlink -f /usr/local/bin/g++
```

CMake пока устанавливается из `apt`, а не последним upstream-релизом.

## vcpkg

vcpkg располагается в `~/vcpkg`, а `/usr/local/bin/vcpkg` ссылается на его исполняемый файл. **Из любой директории можно запустить просто `vcpkg`**.

В `group_vars/development.yml` включены ровно пять библиотек из твоего CMake:

```yaml
vcpkg_libraries:
  freetype: true
  glfw: true
  glm: true
  gtest: true
  vulkan: true
```

Boost, Crow и PostgreSQL сейчас не устанавливаются, как и прежние fmt/spdlog/SDL2 и др.

`vcpkg list` вызывается **единственный раз** в `roles/vcpkg/tasks/main.yml`; отдельные `libraries/*.yml` используют полученный список. GLFW дополнительно ставит только собственные Linux/X11 build-dependencies через apt.

Установить выбранные библиотеки:

```bash
ansible-playbook playbooks/vcpkg.yml -K
```

Установить одну выбранную библиотеку и необходимые общие prerequisites (даже если она выключена в настройке, нужно сначала включить её):

```bash
ansible-playbook playbooks/vcpkg.yml -K --tags vcpkg_glm
ansible-playbook playbooks/vcpkg.yml -K --tags vcpkg_vulkan
```

Для CMake, использующего `find_package`, передать toolchain:

```bash
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$HOME/vcpkg/scripts/buildsystems/vcpkg.cmake"
```

Пакеты vcpkg устанавливаются в *classic mode*, а не через manifest текущего проекта. `vcpkg` сам разрешает транзитивные зависимости.

## Passwordless sudo (явный запуск)

```bash
ansible-playbook playbooks/passwordless_sudo.yml -K
```

Один файл `/etc/sudoers.d/90-ansible-nopasswd-<uid>` для текущего пользователя, `mode: 0440`, проверка `visudo`. Имя пользователя берётся из Ansible facts, не валидируется повторно. Старый файл `/etc/sudoers.d/90-ansible-<username>` из прежней роли удаляется после создания новой записи. Это разрешает `NOPASSWD: ALL`, то есть **полные root-привилегии без пароля**, поэтому в `site.yml` роли нет.

## Конфигурация и проверка

Изменяемые пользователем версии, настройки vcpkg, потоки сборки хранятся в **одном файле** `group_vars/development.yml`; повторных объявлений в `roles/defaults/` нет. В `roles/cpp/vars/main.yml` только производные пути: рабочая директория и системный префикс.

Проверка Debian-семейства находится только в `roles/preflight/tasks/main.yml` и выполняется один раз на playbook (в том числе с `--tags`). Специфические проверки параметров роли остаются там, где они нужны.

```bash
ansible-playbook playbooks/site.yml --syntax-check
ansible-playbook playbooks/vcpkg.yml --syntax-check
ansible-playbook playbooks/gcc_cleanup.yml --syntax-check
```

`--check` не гарантирует успех первой сборки GCC/vcpkg: команды компиляции не могут быть корректно симулированы. Полную сборку GCC и установку vcpkg нужно проверять на целевой системе; они не запускались при подготовке архива.
