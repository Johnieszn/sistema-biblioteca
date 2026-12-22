

\# Sistema de Biblioteca



Sistema de gerenciamento de acervo bibliográfico desenvolvido em linguagem C.



O projeto permite cadastrar, consultar, listar e organizar livros por ano de publicação. Foi desenvolvido inicialmente como uma atividade acadêmica e posteriormente revisado para aprimorar a validação de entradas e a organização do código.



\## Funcionalidades



\- Cadastro de livros com código, título, autor, área, ano de publicação e editora.

\- Listagem de todos os livros cadastrados.

\- Pesquisa de livros por código.

\- Ordenação dos livros por ano de publicação utilizando Bubble Sort.

\- Validação de entradas numéricas e textuais.

\- Prevenção de códigos duplicados.

\- Limite de 20 livros no acervo.



\## Tecnologias utilizadas



\- Linguagem C

\- GCC (compilador)

\- Git e GitHub



\## Como executar



\### Pré-requisitos



\- GCC instalado.

\- Terminal ou ambiente de desenvolvimento compatível com C.



\### Compilação



Na pasta do projeto, execute:



```bash

gcc src/main.c -o biblioteca.exe -Wall -Wextra -std=c11

```



\### Execução



No Windows PowerShell:



```powershell

.\\biblioteca.exe

```



\## Estrutura do projeto



```text

sistema-biblioteca/

├── src/

│   └── main.c

├── .gitignore

├── .gitattributes

└── README.md

```



\## Observações



Os livros cadastrados são armazenados temporariamente na memória. Portanto, os dados são perdidos quando o programa é encerrado.



O projeto tem como objetivo praticar conceitos fundamentais da linguagem C, como estruturas, funções, ponteiros, vetores, manipulação de strings e algoritmos de busca e ordenação.



