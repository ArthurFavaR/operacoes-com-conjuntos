# Operações com Conjuntos em C

Sistema interativo de terminal, escrito em linguagem C, que aplica conceitos de **Matemática Discreta**: operações com conjuntos, busca linear, ordenação com Bubble Sort, relações binárias e classificação de funções.

> Trabalho acadêmico da disciplina de Matemática Discreta.

---

## Sumário

- [Finalidade](#finalidade)
- [Funcionalidades](#funcionalidades)
- [Tecnologias utilizadas](#tecnologias-utilizadas)
- [Requisitos](#requisitos)
- [Estrutura do projeto](#estrutura-do-projeto)
- [Instalação do compilador](#instalação-do-compilador)
- [Compilação](#compilação)
- [Execução](#execução)
- [Exemplo de uso](#exemplo-de-uso)
- [Exemplos prontos (pasta `exemplos/`)](#exemplos-prontos-pasta-exemplos)
- [Testes realizados](#testes-realizados)
- [Documentação completa](#documentação-completa)
- [Autoria](#autoria)
- [Licença](#licença)

---

## Finalidade

O programa mostra, na prática, como as definições matemáticas de conjuntos e funções se transformam em algoritmos. Cada operação foi implementada a partir da sua definição formal. Por exemplo, `A − B = { x | x ∈ A e x ∉ B }` vira um laço que percorre A e mantém apenas os elementos não encontrados em B.

## Funcionalidades

| Opção | Funcionalidade | Descrição |
|:---:|---|---|
| 1 | Cadastrar conjunto A | Lê a quantidade e os elementos (inteiros positivos, negativos ou zero). Recusa duplicados. |
| 2 | Cadastrar conjunto B | Igual ao conjunto A. |
| 3 | Exibir conjuntos | Mostra A, B e U com a cardinalidade de cada um. |
| 4 | União (A ∪ B) | Elementos que estão em A **ou** em B, sem repetição. |
| 5 | Interseção (A ∩ B) | Elementos que estão em A **e** em B. |
| 6 | Diferença (A − B) | Elementos de A que não estão em B. |
| 7 | Diferença (B − A) | Elementos de B que não estão em A. |
| 8 | Definir universo (U) | Cadastra U e verifica se A ⊆ U e B ⊆ U. |
| 9 | Complementares | Calcula A' = U − A e B' = U − B (somente se A ⊆ U e B ⊆ U). |
| 10 | Buscar elemento | Busca linear em A e B, com o número de comparações. |
| 11 | Ordenar conjuntos | Bubble Sort crescente em A, B, U ou no resultado de qualquer operação. |
| 12 | Relações e funções | Verifica se R ⊆ A × B, se R é função e se é injetora, sobrejetora ou bijetora. |
| 0 | Sair | Encerra o programa. |

Validações incluídas:

- Entradas não numéricas (ex.: `abc`, `12x`) são rejeitadas.
- Não é possível ultrapassar os limites (50 elementos por conjunto).
- Elementos e pares ordenados repetidos são recusados.
- As operações avisam quando um conjunto ainda não foi cadastrado.
- Quando um resultado é vazio (∅), o programa explica o motivo.

## Tecnologias utilizadas

- **Linguagem C**, padrão **C99**.
- **GCC** (GNU Compiler Collection) para compilar.
- Somente a biblioteca padrão do C (`stdio.h`, `stdlib.h`, `string.h`). No Windows também é usada a `windows.h`, que já acompanha o compilador, apenas para exibir acentos no console.
- **Git** e **GitHub** para versionamento e publicação.

## Requisitos

| Sistema | O que é necessário |
|---|---|
| Windows 10 ou 11 | GCC do **MinGW-w64** (recomendado: instalar pelo MSYS2) |
| Ubuntu Linux | Pacote `build-essential` (inclui o GCC) |

Não é necessário instalar nenhuma biblioteca adicional.

## Estrutura do projeto

```text
operacoes-com-conjuntos/
├── .github/
│   └── workflows/
│       └── compilacao.yml      # compila e testa no Ubuntu e no Windows a cada envio
├── docs/
│   └── Documentacao_Projeto_Operacoes_Com_Conjuntos.docx
├── exemplos/
│   ├── 01_demonstracao.txt     # sessão completa com A = {1..5} e B = {4..8}
│   ├── 02_negativos_e_zero.txt
│   ├── 03_vazios_e_validacoes.txt
│   └── 04_relacoes_e_funcoes.txt
├── src/
│   └── main.c                  # código-fonte completo do programa
├── .gitattributes
├── .gitignore
├── CHANGELOG.md
├── LICENSE
└── README.md
```

O código fica em um único arquivo (`src/main.c`) porque o programa é pequeno e isso facilita a leitura e a correção. Dentro dele, as funções estão agrupadas por assunto.

## Instalação do compilador

### Windows (MinGW-w64 pelo MSYS2)

1. Baixe o instalador em <https://www.msys2.org> e instale com as opções padrão (pasta `C:\msys64`).
2. Abra o programa **MSYS2 UCRT64** pelo menu Iniciar e execute:
   ```bash
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc
   ```
   Confirme com `Y` quando for perguntado.
3. Adicione a pasta `C:\msys64\ucrt64\bin` à variável de ambiente **Path** do Windows:
   - pesquise "variáveis de ambiente" no menu Iniciar e abra **Editar as variáveis de ambiente do sistema**;
   - clique em **Variáveis de Ambiente...**, selecione **Path** (em "Variáveis de usuário") e clique em **Editar**;
   - clique em **Novo**, digite `C:\msys64\ucrt64\bin` e confirme tudo com **OK**.
4. Abra um **novo** Prompt de Comando e verifique:
   ```bat
   gcc --version
   ```

### Ubuntu Linux

```bash
sudo apt update
sudo apt install build-essential
gcc --version
```

## Compilação

Abra o terminal **na pasta raiz do projeto** (a pasta que contém `src/`) e execute:

**Ubuntu:**

```bash
gcc -std=c99 -Wall -Wextra -pedantic src/main.c -o conjuntos
```

**Windows (Prompt de Comando ou PowerShell):**

```bat
gcc -std=c99 -Wall -Wextra -pedantic src\main.c -o conjuntos.exe
```

| Parâmetro | Significado |
|---|---|
| `-std=c99` | Compila seguindo o padrão C99 da linguagem. |
| `-Wall` | Ativa os avisos mais comuns sobre possíveis erros. |
| `-Wextra` | Ativa avisos adicionais. |
| `-pedantic` | Avisa sobre qualquer recurso fora do padrão escolhido. |
| `src/main.c` | Arquivo de código-fonte que será compilado. |
| `-o conjuntos` | Nome do executável gerado. |

Se o comando terminar sem nenhuma mensagem, a compilação deu certo.

## Execução

**Ubuntu:**

```bash
./conjuntos
```

**Windows – Prompt de Comando (cmd):**

```bat
conjuntos.exe
```

**Windows – PowerShell:**

```powershell
.\conjuntos.exe
```

## Exemplo de uso

Trecho de uma execução real (os números após cada `:` foram digitados pelo usuário):

```text
Escolha uma opção: 4

--- UNIÃO  A ∪ B = { x | x ∈ A ou x ∈ B } ---
Conjuntos envolvidos:
  A = {3, 1, 5, 2, 4}   |A| = 5
  B = {8, 4, 6, 5, 7}   |B| = 5
Resultado:
  A ∪ B = {3, 1, 5, 2, 4, 8, 6, 7}   |A ∪ B| = 8

Escolha uma opção: 5

--- INTERSEÇÃO  A ∩ B = { x | x ∈ A e x ∈ B } ---
Conjuntos envolvidos:
  A = {3, 1, 5, 2, 4}   |A| = 5
  B = {8, 4, 6, 5, 7}   |B| = 5
Resultado:
  A ∩ B = {5, 4}   |A ∩ B| = 2

Escolha uma opção: 11
...
Escolha: 4
  Antes : {3, 1, 5, 2, 4}
  Depois: {1, 2, 3, 4, 5}   (A ordenado)
  Antes : {8, 4, 6, 5, 7}
  Depois: {4, 5, 6, 7, 8}   (B ordenado)
```

Em um conjunto a ordem não importa: `{3, 1, 5, 2, 4}` e `{1, 2, 3, 4, 5}` são o mesmo conjunto. A ordenação altera apenas a forma de apresentação.

## Exemplos prontos (pasta `exemplos/`)

Cada arquivo contém as respostas de uma sessão inteira, uma por linha. Eles servem para reproduzir os testes sem digitar tudo. Nesse modo, os valores lidos do arquivo **não aparecem** na tela; só aparecem as mensagens do programa.

**Ubuntu:**

```bash
./conjuntos < exemplos/01_demonstracao.txt
```

**Windows – Prompt de Comando (cmd):**

```bat
conjuntos.exe < exemplos\01_demonstracao.txt
```

**Windows – PowerShell:** o PowerShell 5.1 não aceita o operador `<` e altera os dados quando eles são enviados com `Get-Content ... |`. Por isso, use o cmd através do PowerShell:

```powershell
cmd /c "conjuntos.exe < exemplos\01_demonstracao.txt"
```

| Arquivo | O que demonstra |
|---|---|
| `01_demonstracao.txt` | Cadastro (com entrada inválida e duplicado), todas as operações, U = {1..10}, complementares, buscas, ordenação e uma função bijetora. |
| `02_negativos_e_zero.txt` | Conjuntos com valores negativos e zero, buscas e ordenação. |
| `03_vazios_e_validacoes.txt` | Opções inválidas, operações sem cadastro, conjunto vazio, U vazio recusado, A ⊄ U e complementar vazio. |
| `04_relacoes_e_funcoes.txt` | Função não injetora, relação que não é função, par repetido, par fora de A × B e função não sobrejetora. |

## Testes realizados

O programa foi compilado com `gcc -std=c99 -Wall -Wextra -pedantic -Werror` (GCC 6.3.0, MinGW, Windows 11) **sem erros e sem avisos**, e os quatro arquivos de exemplo foram executados com resultados matematicamente corretos.

A compilação no Ubuntu é verificada automaticamente pelo GitHub Actions (arquivo `.github/workflows/compilacao.yml`) sempre que o projeto é enviado ao GitHub. O resultado aparece na aba **Actions** do repositório.

## Documentação completa

O manual completo (instalação passo a passo, manual de uso, conceitos matemáticos, algoritmos e exemplos) está em [`docs/Documentacao_Projeto_Operacoes_Com_Conjuntos.docx`](docs/Documentacao_Projeto_Operacoes_Com_Conjuntos.docx).

## Autoria

- **Aluno(s):** Arthur Fava Ribas
- **Professor(a):** Marcelo Goulart
- **Disciplina:** Estrutura de dados
- **Instituição:** Centro Universitário Unifacvest

## Licença

Distribuído sob a licença **MIT**. Veja o arquivo [`LICENSE`](LICENSE).

A MIT foi escolhida por ser curta, fácil de entender e muito usada em projetos educacionais: qualquer pessoa pode estudar, copiar e reaproveitar o código, desde que mantenha o aviso de autoria.
