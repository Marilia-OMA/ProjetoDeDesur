<p align="center">
  <img src="https://i.redd.it/g16ucsr2rcib1.jpg" width="300" alt="Meme Inicial">
</p>

# 🍰 Sistema de Doceria - LP1

Projeto de CRUD em C++ para gerenciamento de estoque, desenvolvido para a disciplina de Linguagem de Programação 1.

## 🎯 Requisitos Atendidos
* 🧬 **POO:** Uso de Classes, Herança e Polimorfismo (`Produto`, `Bolo`, `Doce`).
* ⚙️ **CRUD:** Operações de inserir, listar, pesquisar, alterar e remover itens.
* 💾 **Arquivos:** Leitura e gravação de dados (`dados.txt`) usando a biblioteca `fstream`.

## 📊 Diagrama de Classes

```mermaid
classDiagram
    class Categoria {
        -string nome
        +getNome() string
    }

    class Produto {
        #string nome
        #float preco
        #int quantidade
        #Categoria categoria
        +exibir()* void
        +getTipo()* string
        +salvarDados(ofstream&)* void
    }

    class Bolo {
        -string SaborBolo
        -double PesoBolo
        +getSaborBolo() string
        +getPesoBolo() double
        +exibir() void
        +getTipo() string
        +salvarDados(ofstream&) void
    }

    class Doce {
        -string TipoDeDoce
        -bool IfDiet
        +getTipoDeDoce() string
        +getIfDiet() bool
        +exibir() void
        +getTipo() string
        +salvarDados(ofstream&) void
    }

    class SistemaDoceria {
        -vector~Produto*~ produtos
        +pesquisar(string nome) int
        +inserir() void
        +listar() void
        +exibirUm() void
        +alterar() void
        +remover() void
        +relatorio() void
        +salvar() void
        +carregar() void
    }

    %% Relacionamentos
    Produto *-- Categoria : Composição
    Produto <|-- Bolo : Herança
    Produto <|-- Doce : Herança
    SistemaDoceria o-- Produto : Agregação
```

## 🛠️ Funcionalidades
* ➕ **Inserir**
* 📋 **Listar todos**
* 🔍 **Exibir um (Pesquisar)**
* ✏️ **Alterar**
* ❌ **Remover**
* 📊 **Relatório**

<img src="https://encrypted-tbn1.gstatic.com/images?q=tbn:ANd9GcS9ajAfuJi9FNKLbbGlFxfxQ6Kxg4gZnjVIx0m9Cvzrp-IwCwbp" width="300">

## 🚀 Como compilar e rodar no terminal
```bash
g++ main.cpp -o doceria
./doceria
```





