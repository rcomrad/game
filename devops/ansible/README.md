# Ansible — настройка Debian/Ubuntu

## Запуск

Установи Ansible и Python:

```bash
sudo apt update && sudo apt install -y ansible python3
```

Запускай из каталога `ansible/` от обычного пользователя. По умолчанию используется `localhost`. Если в системе нет `/usr/bin/sudo.ws`, удали параметр `ansible_become_exe` из `inventory.ini`.

```bash
ansible-playbook playbooks/<playbook>.yml -K [--tags <tag1>,<tag2>] [--skip-tags <tag>]
```

Примеры:

```bash
ansible-playbook playbooks/base.yml -K
ansible-playbook playbooks/base.yml -K --tags packages,zsh
```

`-K` — запрос пароля sudo, `--tags` — выбор задач, `--skip-tags` — исключение задач, `--list-tags` — список доступных тегов. Без тегов выполняется весь плейбук.

Параметры роли можно переопределять через `-e`, например `-e gcc_version=16.2.0`.

## Структура проекта

```text
ansible/
├── README.md
├── ansible.cfg                     # Настройки Ansible
├── inventory.ini                   # Хосты и параметры подключения
├── playbooks/
│   ├── base.yml                    # Базовая настройка системы
│   ├── cpp.yml                     # C++ инструментарий
│   ├── deepseek.yml                # DeepSeek Harness
│   └── vcpkg.yml                   # vcpkg и библиотеки
└── roles/
    ├── base/                       
    │   └── tasks/
    │       ├── main.yml
    │       ├── packages.yml        # Обновление системы и установка пакетов
    │       ├── sudo.yml            # Sudo без пароля для текущего пользователя
    │       ├── zsh.yml             # Zsh и общий Oh My Zsh для всех юзеров
    │       └── zshrc
    ├── cpp/
    │   ├── defaults/
    │   │   └── main.yml            # Версия GCC, пути, потоки сборки, зависимости
    │   └── tasks/
    │       └── main.yml          
    ├── deepseek/
    │   ├── defaults/
    │   │   └── main.yml            # Путь Harness, порт и каталог Node.js
    │   ├── tasks/
    │   │   ├── main.yml
    │   │   ├── update.yml          # Добавление команды rdeepupdate
    │   │   ├── install.yml         # Node.js, pnpm, сборка Harness
    │   │   └── service.yml         # Создание демона
    │   └── templates/
    │       ├── rdeepupdate.sh
    │       └── deepseek.service.j2
    └── vcpkg/
        ├── defaults/
        │   └── main.yml            # Путь, Git ref, triplet, список библиотек
        └── tasks/
            ├── main.yml          
            └── libraries/
                ├── freetype.yml
                ├── glfw.yml
                ├── glm.yml
                ├── gtest.yml
                └── vulkan.yml
```

## DeepSeek Harness

После установки открой в браузере Windows `http://localhost:3080`.
Для авторизации получи ссылку с токеном в Ubuntu:

```bash
sudo journalctl -u deepseek -b -o cat --no-pager | grep -oE 'https?://[^[:space:]]+\?token=[^[:space:]]+' | tail -n 1
```

Вставь полученную ссылку в поле **Enter a login token or link** и нажми **Continue**. Повторная авторизация потребуется если браузер перестанет хранить действующую сессию.
