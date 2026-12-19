# AppBlocker · Windows

Projeto de controle de aplicativos no Windows com painel React e código nativo em C++.

## Como explorar

Experimente adicionar e remover nomes de executáveis no painel web. O código nativo está separado da demonstração visual.

## Desenvolvimento local

O projeto usa React, TypeScript e Vite. Use Node.js 22.13+ e npm. Na raiz do repositório, execute

```sh
cd app-guard-main/app-guard-main
npm ci --legacy-peer-deps
```

Inicie com `npm run dev` e abra o endereço indicado pelo terminal.

## Onde alterar

- [Estrutura da aplicação](app-guard-main/app-guard-main/src/App.tsx)
- [`src/pages/Index.tsx`](app-guard-main/app-guard-main/src/pages/Index.tsx)
- [Dependências e comandos](app-guard-main/app-guard-main/package.json)

O painel mantém os itens em memória. O build web não instala serviços. Os projetos do Visual Studio ficam em ConsoleApplication1 e Project1.

## Validação e publicação

Use `npm test` para rodar a suíte local. Use `npm run lint` para verificar o código. Gere a versão de produção com `npm run build`. Publique o conteúdo de `dist/`. Configure o servidor para devolver `index.html` ao abrir uma rota do aplicativo diretamente.
