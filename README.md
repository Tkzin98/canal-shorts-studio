# Canal Shorts Studio (PRIVATE)

> **IMPORTANTE:** Mantenha este repositório sempre **PRIVADO** conforme `cartoon-shorts/LICENSE.txt`. Os vídeos renderizados são 100% livres para publicar e monetizar comercialmente.

## Elenco Original do Canal (`cartoon-shorts/engine/src/kit/people_cast.cpp`)
- **`kiko` (Protagonista oficial):** Moletom vermelho-carmesim com cordões creme e emblema de raio, cabelo preto espetado e boné amarelo-âmbar virado para trás com aba vermelha.
- **`bia` (Co-protagonista):** Jaqueta varsity azul-cobalto, rabo de cavalo ruivo-castanho dinâmico, sardas e argolas prateadas.
- **`vitor` (Chefe / Rival / Esnobe):** Terno cinza-carvão com gravata verde-esmeralda, lenço dourado, topete grisalho, óculos escuros e cavanhaque.
- **`nina` (Gênia / Tech):** Colete tricô lilás-ameixa sobre camisa menta, fones coral no pescoço, óculos dourados e coques duplos pretos.
- **`bruno` (Grandão / Vizinho):** Colete puffer verde-floresta sobre flanela ferrugem, touca tricô laranja e barba cheia.

## Cidade Diferenciada — `novaCity()` (`cartoon-shorts/engine/src/kit/city_custom.cpp`)
- **`"solaria"` (Avenida Solária):** Prédios mediterrâneos/pastéis vibrantes (`SOLAR CAFE`, `CLOUD BAKERY`, `PIXEL LAB`, `VELO WORKS`, `VINYL CLUB`, `ZEST BISTRO`), mesas de café com guarda-sóis listrados, ponto de ônibus de vidro com mapa iluminado, quiosque de café e varal de luzes.
- **`"boardwalk"` (Orla do Sol):** Lojas costeiras pastéis (`SURFSIDE CAFE`, `GELATO BAY`, `TIDE RECORDS`, `SUNSET TACOS`), calçadão de madeira, guarda-corpo branco, praia de areia com guarda-sóis e oceano turquesa.
- **`"metro"` (Centro Metro):** Centro moderno com letreiros neon verticais luminosos (`RAMEN`, `CYBER`, `24H`, `ARCADE`, `DONUT`), pontos de ônibus modernos e arranha-céus (perfeito para dia ou noite chuvosa).

## Renderização Rápida em Paralelo no GitHub Actions (Full HD `1080×1920`, até 20× paralelo)
1. Edite/crie a cena em `films/<nome>/<nome>.cpp` e valide os stills localmente em segundos.
2. Faça commit + push neste repositório privado.
3. Dispare o workflow (pela aba **Actions** ou via CLI):
```bash
gh workflow run render-short.yml -R Tkzin98/canal-shorts-studio \
  -f scene=films/<nome>/<nome>.cpp \
  -f quality=full \
  -f chunk_seconds=1.5
```
4. Baixe o `.mp4` Full HD pronto (junto com a folha de contato) nos **Artifacts** da execução (~3–5 min para um Short de 20–30 s!).

## Estrutura de Arquivos do Repositório
- `cartoon-shorts/` — Skill completa (`SKILL.md`, motor C++, elenco original, `novaCity()`, templates, cookbook, referências e `scripts/ci_render.py`).
- `films/` — Cenas C++ (`teste_20s`, `cast_showcase`, `city_showcase`).
- `.github/workflows/render-short.yml` — Pipeline de renderização paralela em Full HD no GitHub Actions.
- `previews/` — Vídeo de prévia renderizado (`teste_20s_preview.mp4`).
- `branding/canal-shorts/` — Identidade visual do canal principal:
  - `avatar_kiko_sorrindo.jpg` e `avatar_kiko_estiloso.jpg` (fotos de perfil 1:1)
  - `banner_youtube_2560x1440.jpg` e `banner_youtube_mobile_preview.jpg` (banner oficial + prévia mobile)
  - `elenco_canal.jpg`, `cidade_nova_city.jpg` e `teste_20s_contact_sheet.jpg`
- `branding/arcano-13/` — Identidade visual do canal **Arcano 13**:
  - `banner_arcano13_vermelho_vivo_2560x1440.jpg` (banner oficial final em vermelho vivo escarlate)
  - `banner_arcano13_vermelho_vivo_mobile.jpg` (prévia área segura mobile `1546×423`)
  - `banner_arcano13_carmesim_classico_2560x1440.jpg` e `banner_arcano13_estatua_2560x1440.jpg` (variações alternativas)
