export ZSH="$HOME/.oh-my-zsh"

setopt APPEND_HISTORY

ENABLE_CORRECTION="false"
HIST_STAMPS="dd.mm.yyyy"

plugins=(git)

source "$ZSH/oh-my-zsh.sh"

MAGENTA='%{$fg_bold[magenta]%}'
GREEN='%{$fg_bold[green]%}'
BLUE='%{$fg_bold[blue]%}'
CYAN='%{$fg_bold[cyan]%}'
RED='%{$fg_bold[red]%}'
YELLOW='%{$fg_bold[yellow]%}'
RESET='%{$reset_color%}'

ZSH_LOGIN='%n@%m'
ZSH_PATH='[ %~ ]'
ZSH_GIT='$(git_prompt_info)$(virtualenv_prompt_info)'

PROMPT="
${GREEN}${ZSH_LOGIN}${RESET} ${CYAN}${ZSH_PATH}${RESET} ${RED}${ZSH_GIT}${RESET}
${YELLOW}--> ${RESET}"
