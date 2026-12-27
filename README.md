# prcontract

[English](#guide-en) · [Česky](#guide-cs) · [MIT](LICENSE)

<a name="guide-en"></a>

## English

You have just changed how search works and are ready to open a pull request. Did you link the issue? Did you add a test for the fix? **prcontract** checks your changes against the project's rules before you ask a teammate to review them.

<!-- jpml-release-en -->
### What's new in 0.1.1

- A new portable launcher for Windows x64 lets you run prcontract without installing Python separately.
- The Windows launcher keeps your current working directory and preserves the arguments you enter.
<!-- /jpml-release-en -->

Run the same checks in a terminal and in GitHub Actions. The rules live in [`.prcontract.toml`](.prcontract.toml) at the root of your project. The checks run without a language model.

![prcontract reporting a missing issue link and a warning about a change without tests](assets/check.png)

*The change to `src/search.py` has no linked issue and includes no test changes. Two checks were skipped. Duplicate detection needs GitHub access, and this example has no local commands configured.*

### Run your first local check

For **Windows x64**, install Git, then download [the portable ZIP](https://github.com/jiriproucil/prcontract/releases/download/v0.1.1/prcontract-Windows-x64.zip) and extract the entire archive. Keep `prcontract.exe` together with the included `runtime` folder so the launcher can find Python. You do not need to install Python separately. Open a terminal in your project and use the full path to `prcontract.exe` in place of `prcontract` from step 2 onwards. The launcher keeps your current working directory, so relative paths such as `pr.txt` refer to files in your project. To install from source instead, start at step 1.

1. Install Git and Python 3.11 or later. Download and extract the prcontract source. From its root directory, run the following commands in your Python environment.

   ```sh
   python -m pip install .
   prcontract --version
   ```

2. Switch to the root of the project you want to check. If it has no configuration file yet, run `prcontract init`. Work on a branch where you have already committed the changes you want to review.
3. Save a draft pull request description as `pr.txt`. Replace the issue number, test details and AI disclosure with your own. The default rules expect the English headings below.

   ```text
   Closes #123

   ## What
   Search now ignores capitalization.

   ## Why
   Searches for Prague and PRAGUE should return the same results.

   ## Testing
   I ran both queries against the same set of records.

   AI assistance: none
   ```

4. Compare your branch with the target branch. Replace `origin/main` if your project uses a different base.

   ```sh
   prcontract check --base origin/main --body-file pr.txt
   ```

The check compares commits up to `HEAD`. After adding a test, commit it and run the command again. Changes to `pr.txt` are read directly from the file.

### What the rules check

| Rule | What it checks | Default severity |
| --- | --- | --- |
| `diff-size` | Up to 30 files and 1,000 changed lines after exclusions | Error |
| `issue-link` | An issue reference in the description or a commit, such as `Closes #123` or `Refs #123` | Error |
| `pr-sections` | Meaningful content under `What`, `Why` and `Testing` | Warning |
| `ai-disclosure` | An `AI assistance` line is required. The check flags `none` if it recognizes an AI credit in a commit message. | Error |
| `tests-with-code` | Changes to source files are accompanied by changes to tests | Warning |
| `protected-paths` | The author is allowed to change protected paths | Error |
| `duplicates` | Other open pull requests that refer to the same issue or touch many of the same files | Warning |
| `commands` | Configured local commands finish successfully | Error |

The list of allowed authors for `protected-paths` starts empty. For a local check, pass the username with `--author`. The tool does not read it from Git.

Set `severity` to `error`, `warn` or `off` for each rule. To make a missing test fail the check, edit the existing section in the configuration file.

```toml
[tests-with-code]
severity = "error"
```

The test rule compares file paths. To run tests, set up `[commands].run` and use `prcontract check --run` in a trusted local checkout. The AI disclosure rule compares the author's statement with commit messages. It does not attempt to detect AI-written text.

### GitHub and check results

- To check an existing pull request, run `prcontract check --pr "owner/repo#42"` with the actual repository and number. Private repositories require access through `GH_TOKEN` or `GITHUB_TOKEN`.
- See this project's [workflow](.github/workflows/pr-contract.yml) and [action definition](action.yml) for a working example. The line `uses: ./` loads the action from this repository. In another repository with access to the action, use `uses: jiriproucil/prcontract@v0.1.1`. The workflow reads configuration from the base branch and never runs commands from the proposed changes.
- Use `--format json` for machine-readable results or `--format markdown` for a table. By default, the process exits with `0` for success, `1` for a failed rule at error severity and `2` for a usage, configuration, Git or API error. Use `--fail-on warn` to fail on warnings too.

---

<a name="guide-cs"></a>

## Česky

Upravili jste vyhledávání a chystáte pull request. Nechybí v popisu odkaz na řešený úkol? Přidali jste k opravě i test? **prcontract** zkontroluje změny podle pravidel vašeho projektu ještě předtím, než o revizi požádáte kolegu.

<!-- jpml-release-cs -->
### Co je nového ve verzi 0.1.1

- Nový přenosný spouštěč pro Windows x64 umožňuje používat prcontract bez samostatné instalace Pythonu.
- Spouštěč pro Windows zachová aktuální pracovní složku i zadané argumenty.
<!-- /jpml-release-cs -->

Stejná pravidla můžete spouštět v terminálu i v GitHub Actions. Ukládají se do souboru [`.prcontract.toml`](.prcontract.toml) v kořeni projektu. Program k vyhodnocení nepotřebuje jazykový model.

![Výstup prcontract s chybějícím odkazem na úkol a upozorněním na změnu bez testů](assets/check.png)

*V ukázce chybí odkaz na úkol a soubor `src/search.py` se změnil bez odpovídající změny testů. Dvě kontroly se přeskočily. Hledání duplicit potřebuje GitHub a projekt zatím nemá nastavené vlastní příkazy.*

### První místní kontrola

Pro **Windows x64** nainstalujte Git a rozbalte [přenosný ZIP](https://github.com/jiriproucil/prcontract/releases/download/v0.1.1/prcontract-Windows-x64.zip). Rozbalte celý archiv a ponechte složku `runtime` vedle souboru `prcontract.exe`, aby spouštěč našel přibalený Python. Samostatná instalace Pythonu není potřeba. Otevřete terminál ve svém projektu a začněte krokem 2. Místo `prcontract` zadejte celou cestu k `prcontract.exe`. Spouštěč zachová aktuální pracovní složku, takže relativní cesty jako `pr.txt` odkazují na soubory ve vašem projektu. Pro instalaci ze zdrojů začněte krokem 1.

1. Připravte si Git a Python 3.11 nebo novější. Stáhněte a rozbalte zdroje prcontract. V jejich kořenové složce spusťte následující příkazy ve svém prostředí Pythonu.

   ```sh
   python -m pip install .
   prcontract --version
   ```

2. Přejděte do kořenové složky projektu, který chcete kontrolovat. Pokud dosud nemá konfigurační soubor, vytvořte ho příkazem `prcontract init`. Další kroky provádějte ve větvi se změnami, které už jste uložili do commitů.
3. Připravte si popis pull requestu v souboru `pr.txt`. Upravte číslo úkolu, popis testování a údaj o použití AI podle skutečnosti. Výchozí pravidla očekávají anglické nadpisy, samotný text může být česky.

   ```text
   Closes #123

   ## What
   Vyhledávání nově nerozlišuje malá a velká písmena.

   ## Why
   Dotazy Praha a PRAHA mají vracet stejné výsledky.

   ## Testing
   Ověřil jsem oba dotazy na stejné sadě dat.

   AI assistance: none
   ```

4. Porovnejte svou větev s cílovou větví. Pokud má projekt jiný základ, nahraďte `origin/main` jeho názvem.

   ```sh
   prcontract check --base origin/main --body-file pr.txt
   ```

Kontrola porovnává commity až po `HEAD`. Po doplnění testu uložte jeho změny do commitu a příkaz zopakujte. Úpravy v `pr.txt` se načtou přímo ze souboru.

### Co jednotlivá pravidla hlídají

| Pravidlo | Co ověří | Výchozí výsledek při porušení |
| --- | --- | --- |
| `diff-size` | Nejvýše 30 souborů a 1 000 změněných řádků po odečtení výjimek | Chyba |
| `issue-link` | Odkaz na úkol v popisu nebo commitu, například `Closes #123` nebo `Refs #123` | Chyba |
| `pr-sections` | Vyplněné oddíly `What`, `Why` a `Testing` | Upozornění |
| `ai-disclosure` | Vyplněný řádek `AI assistance`. Hodnota `none` je v rozporu s rozpoznanou zmínkou o použití AI v commitech. | Chyba |
| `tests-with-code` | Ke změně ve zdrojových souborech přibyla také změna testů | Upozornění |
| `protected-paths` | Změnu chráněných cest provedl povolený autor | Chyba |
| `duplicates` | Jiné otevřené pull requesty se stejným úkolem nebo podobným seznamem souborů | Upozornění |
| `commands` | Úspěšný výsledek nastavených místních příkazů | Chyba |

Seznam povolených autorů pro `protected-paths` je zpočátku prázdný. Při místní kontrole uveďte uživatelské jméno pomocí `--author`. Program ho z Gitu nepřebírá.

U každého pravidla můžete nastavit `severity` na `error`, `warn` nebo `off`. Pokud má například změna kódu bez testu kontrolu zastavit, upravte v konfiguraci existující oddíl.

```toml
[tests-with-code]
severity = "error"
```

Pravidlo pro testy porovnává cesty změněných souborů. Samotné testy spustíte až příkazem `prcontract check --run`, pokud jste je nastavili v `[commands].run`. Tuto volbu používejte jen v důvěryhodné místní kopii. Kontrola údajů o AI pracuje s tím, co autor uvedl v popisu a commitech. Autorství textu neodhaduje.

### GitHub a výsledky kontroly

- Pro existující pull request použijte `prcontract check --pr "owner/repo#42"`. Dosaďte skutečný název a číslo. Pro soukromé projekty potřebujete přístup přes `GH_TOKEN` nebo `GITHUB_TOKEN`.
- Pro ukázku nastavení GitHub Actions otevřete [workflow tohoto projektu](.github/workflows/pr-contract.yml) a [definici akce](action.yml). Zápis `uses: ./` načítá akci přímo z tohoto repozitáře. V jiném projektu s přístupem k akci zadejte `uses: jiriproucil/prcontract@v0.1.1`. Workflow čte konfiguraci z cílové větve. Příkazy z kontrolovaných změn nespouští.
- Pomocí `--format json` získáte strojově čitelný výstup. Volba `--format markdown` vytvoří tabulku. Výchozí návratové kódy jsou `0` při úspěchu, `1` při nesplněném pravidle se závažností chyby a `2` při chybě volání, konfigurace, Gitu nebo API. S `--fail-on warn` kontrolu zastaví i upozornění.

[↑ English](#guide-en) · [↑ Česky](#guide-cs)

---

jiriproucil <j.proucil@gmail.com>
