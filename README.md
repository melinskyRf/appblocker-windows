# AppBlocker - Windows Service

> **Projeto Legítimo** - Serviço Windows para controle e bloqueio de processos, útil para administração de sistemas e controles parentais.

[![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus&logoColor=white)](#)
[![Windows](https://img.shields.io/badge/Windows-10/11-0078D4?style=flat-square&logo=windows&logoColor=white)](#)
[![License](https://img.shields.io/badge/License-MIT-yellow.svg)](#)

## Sobre o Projeto

O **AppBlocker** é um serviço Windows que monitora e termina processos bloqueados. Lê uma lista de processos proibidos de um arquivo de configuração e os encerra automaticamente.

### Objetivo Educativo

- Desenvolvimento de serviços Windows com C++
- Uso de APIs de processos do Windows
- Monitoramento contínuo de processos
- Gerenciamento de arquivos de configuração

## Funcionalidades

- Execução como serviço Windows
- Leitura de lista de processos bloqueados
- Polling a cada 300ms
- Reload automático quando o arquivo muda
- Logging de processos terminados

## Tecnologias

| Tecnologia | Uso |
|------------|-----|
| C++ | Linguagem principal |
| Windows API | Serviços, processos |
| Visual Studio | IDE |

## Como Usar

1. Compile o projeto no Visual Studio
2. Instale como serviço:
```cmd
sc create AppBlocker binPath= "C:\Program Files\AppBlocker\AppBlocker.exe"
sc start AppBlocker
```

3. Configure `blocked.txt`:
```
notepad.exe
chrome.exe
firefox.exe
```

## Estrutura

```
PRocjsct/
├── ConsoleApplication1/
│   └── ConsoleApplication1.cpp   # Código principal do serviço
├── app-guard-main/
│   └── AppBlocker/main.cpp       # Placeholder
└── README.md
```

## Autor

**Rafael Melinsky** - Desenvolvedor

- GitHub: [@melinskyRf](https://github.com/melinskyRf)

---

> ✅ **Projeto Legítimo** - Ferramenta de administração de sistemas.
