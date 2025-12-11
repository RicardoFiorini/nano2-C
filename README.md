# Nano 2.0 — Editor de Texto em Terminal (C)

Um editor de texto minimalista estilo **GNU Nano**, escrito em **C puro**, para rodar direto no terminal. Este projeto demonstra habilidades em manipulação de entrada em tempo real, buffers dinâmicos, renderização manual com escape sequences ANSI, e arquitetura modular de software em baixo nível.

---

## 🧠 Destaques Técnicos

- **Modo raw do terminal** com `termios`
- **Leitura byte a byte** com `getchar()` e `read()`
- **Navegação com setas**, `Backspace`, `Delete`, `Enter`, etc.
- **Edição de arquivos `.txt`**
- **Buffer de texto dinâmico com `realloc()`**
- **Scroll vertical e horizontal**
- **Barra de status e mensagens temporárias**
- **Organização modular** (`editor.c`, `buffer.c`, `terminal.c`)

---

## 📂 Estrutura do Projeto

```
.
├── Makefile
├── main.c
├── editor.c
├── buffer.c
├── terminal.c
├── editor.h
├── buffer.h
└── terminal.h
```

---

## 🚀 Como Usar

### 1. Compilar

```bash
make
```

### 2. Rodar

```bash
./nano2 nome-do-arquivo.txt
```

### 3. Comandos

| Tecla          | Ação                      |
|----------------|---------------------------|
| `Ctrl + Q`     | Sair                      |
| `Setas`        | Mover o cursor            |
| `Backspace`    | Apagar caractere          |
| `Delete`       | Apagar caractere (forward)|
| `Enter`        | Nova linha                |
| Caracteres     | Inserção no texto         |

---

## 🛠 Compiladores Suportados

- GCC (Linux/macOS)
- MinGW (Windows via terminal)
- Clang (Apple Clang)

---

## ⚠️ Limitações atuais

- Não salva alterações automaticamente (`Ctrl + S` será adicionado)
- Não há suporte a syntax highlighting ainda
- Apenas arquivos texto simples (.txt)

---

## ✅ Ideal para demonstrar

- Manipulação de terminal em baixo nível
- Programação C moderna e organizada
- Estrutura modular e extensível
- Projetos de portfólio e entrevistas técnicas

---

## 📜 Licença

MIT — Livre para usar, modificar e distribuir.

---

## ✨ Autor

**Ricardo Fiorini**  
Engenheiro de Computação • Desenvolvedor de Software  
[github.com/ricardofiorini](https://github.com/ricardofiorini)
