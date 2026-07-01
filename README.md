# parallel-aob-finder

Um scanner de assinatura de memória (AoBScan) ultra rápido e paralelo, desenvolvido em C++ nativo utilizando APIs nativas do Windows (Win32). Projetado especificamente para escanear a memória virtual do emulador BlueStacks (`HD-Player.exe`) e extrair offsets dinâmicos em tempo real.

Criado por **RoutXzP**.

---

## 🚀 Recursos

- **Escaneamento Paralelo (Multi-thread):** Divide e conquista. A tabela de páginas de memória é distribuída de forma balanceada entre os núcleos do processador (`std::thread`), reduzindo o tempo de varredura drasticamente.
- **Suporte a Wildcards:** Permite buscas flexíveis usando curingas/wildcards (`??` ou `?`) para lidar com bytes dinâmicos ou instruções mutáveis.
- **Ofuscação de Strings Embutida:** Utiliza o algoritmo XOR dinâmico com chave indexada do Shayan `((index % 52) + 56)` para esconder strings de configuração, labels e títulos do binário compilado.
- **Acesso Eficiente à Memória:** Consulta apenas páginas de memória física válidas (`MEM_COMMIT`) e com direitos de escrita e leitura (`PAGE_READWRITE` e `PAGE_EXECUTE_READWRITE`), minimizando overheads e falhas de leitura.
- **Zero Dependências Externas:** Escrito puramente com a Win32 API e a biblioteca padrão do C++ (STL). Compila de forma nativa e estática sem necessidade de DLLs extras.

---

## 📁 Estrutura do Projeto

```text
AobFinder/
├── memory/
│   ├── Process.hpp / Process.cpp    # Consulta de PID e handles via Toolhelp32
│   └── Scanner.hpp / Scanner.cpp    # Motor do AoBScan paralelo e VirtualQueryEx
├── utils/
│   ├── XorStr.hpp                   # Decodificador XOR dinâmico de strings
│   └── Logger.hpp                   # Formatação de outputs do terminal do cheat
└── main.cpp                         # Inicialização, fluxo principal e exibição
```

---

## 🛠️ Como Compilar

### Requisitos:
- **Visual Studio 2022** (com C++ Build Tools instalado)
- **Windows SDK 10 ou 11**

### Via Terminal (Developer PowerShell / Command Prompt):
Acesse a pasta raiz do projeto e execute o MSBuild para compilar a build otimizada em x64:
```bash
msbuild AobFinder.sln /p:Configuration=Release /p:Platform=x64
```
O executável compilado de alto desempenho será gerado em `x64/Release/AobFinder.exe`.

---

## 💻 Exemplo de Uso (Assinaturas)

A lista de assinaturas pode ser facilmente editada dentro do `main.cpp`. Exemplo de configuração padrão para localização de ossos no emulador:

```cpp
std::vector<ScanTarget> targets = {
    { "COLLIDER",      "00 00 80 3F 00 00 80 3F 00 00 80 3F ? ? ? ? 00 00 80 3F", false },
    { "HEAD",          "00 00 80 3F ? ? ? ? 00 00 80 3F 00 00 80 3F 00 00 80 3F", true },
    { "NECK",          "00 00 80 3F ? ? ? ? ? ? ? ? 00 00 80 3F 00 00 80 3F", true }
};
```

---

## ⚡ Detalhes de Performance

Diferente de scanners simples e sequenciais de memória que lêem bloco a bloco na mesma thread, o `parallel-aob-finder` mapeia o espaço de endereçamento virtual inteiro via `VirtualQueryEx` e despacha fatias de endereços de forma assíncrona. Isso faz com que varreduras inteiras de gigabytes na RAM do emulador terminem em frações de segundos.

---

## 📄 Licença & Isenção de Responsabilidade

Este projeto foi construído para fins de estudo de engenharia reversa e segurança de software. O autor não se responsabiliza por eventuais usos ilícitos ou em violação aos termos de serviço de quaisquer jogos.
