[beta]
# 📄 Code Update Report

**Desenvolvedor(a):** [Lucas de Hollanda Coelho Pereira] 
**E-mail:** [lucasdehollanda3@gmail.com]
**Data da entrega:** [28/10/2025]  
**Branch utilizada:** [main]

---

## 1. Resumo das Atividades Realizadas

- Criação do view utilizando a ferramenta Qt Creator v17.0.2

- Lógica de adição e pesquisa por hosts na navbar da aplicação e opção de remover e checar conexão diretamente no host

## 2. Arquivos Modificados ou Criados

Arquivos Criados

Admin-Tools/CMakeLists.txt
Admin-Tools/CMakeLists.txt.user
Admin-Tools/main
Admin-Tools/README.md
Admin-Tools/build/Desktop_Qt_6_10_0_MinGW_64_bit-Debug/%

---

## 3. Novas Bibliotecas/Dependências Adicionadas


Este projeto foi desenvolvido utilizando o **Qt Creator** (como IDE) e o **Qt Designer** (para o design de interfaces). As dependências reais do projeto são as bibliotecas (módulos) do **Qt Framework** que são lidas pelo sistema de build (QMake ou CMake).

### Módulos Qt Essenciais

O projeto requer os seguintes módulos do Qt Framework, que devem ser instalados na máquina de desenvolvimento e incluídos nas configurações de build (ex: arquivo `.pro` do QMake):

* **`Core` (QtCore):**
    * **Finalidade:** Módulo base do Qt, fornecendo as classes principais, como o sistema de objetos Qt, manipulação de *threads*, arquivos, estruturas de dados (listas, mapas), temporizadores e recursos de rede de baixo nível.
    * **Dependência Técnica:** Essencial para qualquer aplicação Qt.
* **`Gui` (QtGui):**
    * **Finalidade:** Fornece as classes base para sistemas de janelas, gerenciamento de eventos, OpenGL, imagens 2D, fontes e gráficos.
    * **Dependência Técnica:** Necessário para qualquer aplicação gráfica, mesmo as baseadas em Widgets.
* **`Widgets` (QtWidgets):**
    * **Finalidade:** Contém as classes prontas para interfaces de usuário clássicas, como `QMainWindow`, `QPushButton`, `QLabel`, *layouts* e o suporte para os arquivos `.ui` criados no Qt Designer.
    * **Dependência Técnica:** Obrigatório para aplicações baseadas em Qt Widgets.

### Ferramentas de Desenvolvimento

As seguintes ferramentas são usadas durante o desenvolvimento, mas **não** são bibliotecas que a aplicação final precisa para rodar (elas criam o código necessário):

* **Qt Creator (IDE):**
    * **Função:** Ambiente de Desenvolvimento Integrado utilizado para edição de código, gerenciamento do projeto (via QMake ou CMake), compilação, e depuração.
* **Qt Designer (ou a integração do Designer no Creator):**
    * **Função:** Ferramenta gráfica utilizada para criar e editar os arquivos `.ui` (User Interface). O arquivo `.ui` é compilado em código C++ (via `uic` - User Interface Compiler) durante o build, que é então usado pela biblioteca `QtWidgets`.

### Dependências do Sistema (Para Deploy)

Para que a aplicação final funcione em um computador de usuário sem o Qt SDK instalado, é necessário incluir as seguintes dependências de tempo de execução (*runtime*), que variam conforme o sistema operacional e a versão do compilador:

* **Bibliotecas Compartilhadas do Qt (`.dll`, `.so`, `.dylib`):** Os arquivos de biblioteca dinâmica para os módulos usados (ex: `Qt6Core.dll`, `Qt6Widgets.dll`).
* **Plugins do Qt:** Plugins específicos que a aplicação possa precisar, como *platforms* (para integração com o sistema operacional, ex: `qwindows.dll`), *image formats*, etc.
* **Ferramentas de Distribuição:** Recomenda-se o uso de ferramentas como **`windeployqt`** (Windows) ou **`macdeployqt`** (macOS) para coletar e empacotar essas dependências de forma automática para a distribuição.
* **Bibliotecas do Compilador:** Bibliotecas de tempo de execução do compilador C++ (ex: MSVC Redistributables no Windows, `libstdc++` no Linux) usadas na compilação do projeto.

---

## 4. Comandos Necessários Após as Alterações

### 1. Requisitos de Ferramentas (Build System)

Antes de rodar, certifique-se de que as seguintes ferramentas estejam instaladas e acessíveis via linha de comando:

* **Compilador C++:** GCC, Clang (Linux/macOS) ou MSVC (Windows).
* **CMake ou QMake:** O sistema de build utilizado pelo projeto.
* **Qt SDK:** As bibliotecas do Qt Framework correspondentes à versão utilizada.

### 2. Configuração e Build (Usando CMake)

```bash

mkdir build
cd build


cmake ..
cmake --build .
```

### 3. Rodando a Aplicação pelo Devcontainer (XLaunch)

Como trata-se de um projeto Qt com interface rodando de dentro do Docker para o Windows, precisamos exportar o "display" usando um servidor X11.

1. Abra o **XLaunch** (VcXsrv) no Windows. Certifique-se de ir avançando e marcar a opção **"Disable access control"** (sem isso, rola erro de permissão X11).
2. No terminal, passe a variável pro container saber pra onde mandar a tela:
   ```bash
   export DISPLAY=host.docker.internal:0.0
   ```
   *(Caso não use Docker Desktop e sim WSL raiz, tente com o IP do painel resolv: `export DISPLAY=$(cat /etc/resolv.conf | grep nameserver | awk '{print $2}'):0.0`)*
3. Dentro da pasta `build`, dispare o executável:
   ```bash
   ./AdminTools
   ```
