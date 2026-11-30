# Context — CineDoom CLI

## Visão Geral

CineDoom é um sistema de gerenciamento de cinema desenvolvido em C para a disciplina de Algoritmos e Estruturas de Dados 1. O projeto implementa um CRUD completo com persistência em disco para gerenciar filmes, sessões, salas e ingressos.

## Arquitetura

### Estrutura de Pastas

```
cinedoom-cli/
├── include/          # Headers (.h) com declarações
├── src/              # Implementação (.c)
├── dados/            # Arquivos binários de persistência
├── docs/             # Documentação (SPEC.md, PROGRESSO.md)
└── README.md         # Instruções gerais
```

### Módulos

| Módulo | Responsabilidade |
|--------|------------------|
| `tipos.h` | Enums, structs e constantes globais |
| `filmes.c` | CRUD de filmes com lista simplesmente encadeada |
| `sessoes.c` | CRUD de sessões com lista duplamente encadeada e detecção de conflito |
| `ingressos.c` | Venda/cancelamento de ingressos com mapa de assentos |
| `utils.c` | Funções auxiliares de I/O e validação |
| `main.c` | Menu principal e integração dos módulos |

## Estruturas de Dados

- **Filmes**: Lista simplesmente encadeada ordenada por código
- **Sessões**: Lista duplamente encadeada ordenada por data/hora (conflito de horário em O(n))
- **Ingressos**: Lista simplesmente encadeada (inserção no fim)
- **Assentos**: Matriz estática 10×12 dentro de cada sessão
- **Salas**: Vetor constante de 4 salas fixas

## Regras de Negócio

Total de **14 regras** implementadas:

- RN01–RN05: Validações básicas (códigos únicos, referências, ocupação)
- RN06–RN08: Validações temporais (data/hora passada, sessão encerrada, sala lotada)
- RN09–RN10: Restrições de alteração (duração com sessões, sala/data/hora com ingressos)
- RN11–RN14: Dados e persistência (duração 30–360min, horário 06:00–01:00, auto-incremento contínuo)

## Persistência

Os dados são salvos em 3 arquivos `.bin` na pasta `dados/`:

- `filmes.bin`: Registros de filmes sem ponteiros
- `sessoes.bin`: Registros de sessões sem a matriz de assentos
- `ingressos.bin`: Registros de ingressos

A matriz de assentos é **reconstruída em memória** a partir dos ingressos no carregamento.

**Ordem de carregamento obrigatória:** filmes → sessões → ingressos

## Como Compilar

```bash
gcc src/main.c src/filmes.c src/sessoes.c src/ingressos.c src/utils.c -I include -o cinedoom
./cinedoom
```

## Fluxo de Entrada

Menus hierárquicos:
1. Menu Principal → [1] Filmes, [2] Sessões, [3] Salas, [4] Ingressos, [0] Sair
2. Cada módulo → [1] Criar, [2] Listar/Consultar, [0] Voltar
3. Listagem → Selecionar item → Ver detalhes → [1] Atualizar, [2] Deletar, [0] Voltar

## Decisões de Design

- **Listas encadeadas sobre arrays**: Flexibilidade de tamanho sem pré-alocação
- **Lista duplamente encadeada para sessões**: Facilita busca de conflitos em ambas as direções
- **Matriz de assentos estática (10×12)**: Evita alocação dinâmica, dimensiona todas as salas
- **Separação `include/src`**: Padrão profissional, mas simples
- **Sem `const` ou `static`**: Simplicidade didática
- **Comentários `//` em português**: Legibilidade para estudantes

## Padrões de Validação

Todas as entradas seguem o mesmo padrão:
1. Lê valor com `lerInt()` ou `lerString()` (já valida tipo)
2. Aplica regra de negócio específica
3. Exibe mensagem de erro ou sucesso
4. Retorna para o menu sem descartar a entrada

## Próximos Passos (Opcional)

- Adicionar busca por nome/filtro
- Relatório de ocupação por sala
- Backup automático de dados
- Validação de email ou CPF do cliente
