# hl_cli

Declarative CLI parser for **H** (`hlc` `v0.3.3+`). Licensed under Apache-2.0.

## Features

- `CliApp`, `Subcommand`, `ArgDef`, and `ArgGroup` builders for boolean flags, count flags, typed options (`String`, `I64`, `U64`, `F64`), repeatable options, choices, positionals, and nested subcommands.
- Flag and option syntax: `-v`, `-vvv`, `--verbose`, `--flag=true`, `--flag=false`, bundled short flags (`-vh`), `--port 8080`, `--port=8080`, `-p 8080`, `-p=8080`, `-p8080`, and end-of-options `--`.
- Option modifiers on `ArgDef`: `with_i64_range`, `with_f64_range`, `with_delimiter`, `with_default_missing`, `with_value_name`, `with_choices`, `with_alias`, `with_multiple`, `with_hidden`, and `with_global`.
- Declarative constraints on `CliApp` and `Subcommand`: `conflicts_with`, `requires_arg`, `add_group` (mutually exclusive and/or required argument groups), `global_flag`, and `global_opt`.
- Precedence-aware parsing via `parse_with_defaults(argv, config_defaults)` enforcing **CLI > Environment > Config defaults > Built-in default**.
- Typed accessors on `CliMatches`: `get_flag`, `get_count`, `get_str`, `get_str_or`, `get_strs`, `get_i64`, `get_i64_or`, `get_u64`, `get_u64_or`, `get_f64`, `get_f64_or`, `get_bool_or`, `is_present`, `positionals`, `subcommand`, and `subcommand_matches`.
- Auto-generated `--help` / `--version`, typo suggestions, shell completions (`render_completions` for `bash`, `zsh`, `fish`), troff `man(1)` pages (`render_manpage`), and GitHub-Flavored Markdown docs (`render_markdown_help`).

## Usage

```h
import "hl_cli" as cli
import "std/map" as map

def example(argv: Array[String]) -> Void
  app = cli.CliApp.new("srv", "1.0.0", "HTTP server")
  app.global_flag("verbose", "v", "verbose", "Verbose logging")
  app.add_arg(cli.i64_arg("port", "p", "port", "Listen port", "8080", "SRV_PORT").with_i64_range(1, 65535))
  app.add_arg(cli.opt_arg("color", "c", "color", "Color output", "auto").with_default_missing("always"))
  app.add_arg(cli.opt_arg("output", "o", "output", "Output path").with_value_name("PATH"))
  app.add_arg(cli.opt_arg("langs", "L", "langs", "Target languages").with_delimiter(','))

  cfg = map.Map[String, String].new()
  cfg.set("port", "9000")

  match app.parse_with_defaults(argv, cfg)
  when .ok(m)
    if m.is_help()
      puts(m.help_text)
    elsif m.is_version()
      puts(m.version_text)
    else
      _ = m.get_flag("verbose")
      _ = m.get_u64_or("port", 8080)
      _ = m.is_present("port")
    end
  when .err(msg)
    puts(msg)
  end
end
```

## Testing

```sh
make test
```
