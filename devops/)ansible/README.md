# Ansible: developer workstation (localhost)

Небольшой расширяемый набор Ansible-ролей для **Debian / Ubuntu**. Выполняется на той же машине, где запущен Ansible, **без SSH**.

## Структура

```text
ansible/
├── ansible.cfg
├── inventory.ini
├── playbooks/
│   ├── base.yml               # базовые утилиты
│   ├── cpp.yml                # CMake и актуальный GCC/G++
│   └── site.yml               # обе роли
└── roles/
    ├── base/
    │   ├── defaults/main.yml  # список обычных пакетов
    │   └── tasks/main.yml
    └── cpp/
        ├── defaults/main.yml  # зависимости сборки
        └── tasks/main.yml
```

## 1. Установить Ansible

На свежей Ubuntu/Debian:

```bash
sudo apt-get update
sudo apt-get install -y ansible python3
```

Команды ниже выполнять **из корня `ansible-dev-setup`** и **под обычным пользователем**, имеющим доступ к sudo.

## 2. Запуск

Только базовые пакеты (git, gitk, curl, nano, vim, jq, ripgrep и т. п.):

```bash
ansible-playbook playbooks/base.yml -K
```

Только C++ (CMake, Ninja, GDB и GCC/G++ 16.2.0 из исходников):

```bash
ansible-playbook playbooks/cpp.yml -K
```

Оба сценария сразу:

```bash
ansible-playbook playbooks/site.yml -K
```

`-K` запрашивает пароль sudo. Для локального подключения используется `inventory.ini`, заданный в `ansible.cfg`.

Проверить синтаксис без установки:

```bash
ansible-playbook playbooks/site.yml --syntax-check
```

`--check` не является надёжным способом проверки *первой* сборки GCC (файлы, которые должны появиться после распаковки/сборки, отсутствуют).

## 3. Версии и компиляторы

**GCC:** по умолчанию задана **16.2.0** — новейший стабильный релиз на дату создания проекта (но не автоматический `latest` из репозитория). Фиксированная версия делает результат воспроизводимым. Изменить её можно в `group_vars/development.yml` или разово:

```bash
ansible-playbook playbooks/cpp.yml -K -e gcc_version=15.3.0
```

GCC собирается из официального архива GNU в `/opt/toolchains/gcc-<версия>/`. Это ресурсоёмкая операция: возможны часы сборки и много гигабайт диска; на слабой машине уменьшите `gcc_build_jobs` до 1.

По умолчанию `/usr/local/bin/gcc` и `/usr/local/bin/g++` становятся ссылками на выбранную версию, а `/usr/bin/gcc` и `/usr/bin/g++` **не трогаются**. Большинство стандартных PATH предпочитает `/usr/local/bin`; убедитесь командой `command -v g++`.

Если не хотите менять активный компилятор, задайте в `group_vars/development.yml`:

```yaml
gcc_activate: false
```

Тогда используйте компилятор напрямую: `/opt/toolchains/gcc-16.2.0/bin/g++` или настройте `CC`/`CXX` для CMake.

**CMake:** устанавливается из стандартных apt-репозиториев вашей версии дистрибутива. Это **не обязательно новейшая upstream-версия**. При необходимости позже добавим отдельный способ установки свежего CMake от Kitware.

Проверка после установки:

```bash
command -v gcc g++ cmake
g++ --version
cmake --version
```

## 4. Расширение

1. Дополнить `base_packages` в `roles/base/defaults/main.yml` или `cpp_build_packages` в `roles/cpp/defaults/main.yml`.
2. Для отдельной задачи создать новую роль `roles/<имя>/tasks/main.yml` и при необходимости её `defaults/main.yml`.
3. Добавить `playbooks/<имя>.yml` по образцу `base.yml`.
4. Включить роль в `playbooks/site.yml`, если она должна выполняться при полной настройке.

Другие скрипты из исходной свалки пока **не запускаются**: пользователь, SSH, zsh, сервер, nginx, VPN и т. д. заслуживают отдельных ролей и сознательного включения.

## Замечания по безопасности и повторному запуску

- Нет создания пользователей с зашитыми паролями, `NOPASSWD:ALL`, копирования root SSH-ключей или изменений sshd.
- Нет автоматического `apt upgrade`/`dist-upgrade` — обновляются только необходимые пакеты и индекс apt.
- Большинство задач идемпотентны: повторный запуск не должен снова собирать ту же уже установленную версию GCC.
- GCC скачивается по HTTPS с GNU. Для более строгой проверки происхождения архива можно добавить проверку подписи/контрольной суммы перед распаковкой.
- По умолчанию сборка GCC может израсходовать много места в `/var/tmp` и `/usr/local/src`; исходники и build-каталог остаются для последующих запусков/отладки.
- Роль `cpp` **намеренно не поддерживает полностью корректный check mode** для новой версии GCC.
