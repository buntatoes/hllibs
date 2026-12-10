# hl_cli

Declarative CLI parser for **H** (`hlc` `v0.3.3+`). Licensed under Apache-2.0.

## Features

- `CliApp`, `Subcommand`, and `ArgDef` builders for boolean flags, string/integer options, positionals, and nested subcommands.
- Flag syntax: `-v`, `--verbose`, `--flag=true`, `--flag=false`, and bundled short flags (`-vh`).
- Option syntax: `--port 8080`, `--port=8080`, `-p 8080`, `-p=8080`, `-p8080`.
- End-of-options `--`, required argument/option validation, environment variable fallback, defaults, and auto `--help` / `--version`.
- Typed accessors (`get_flag`, `get_str`, `get_i64`, `positionals`, `subcommand`, `subcommand_matches`) and `Result` error reporting.

## Usage

```h
import "hl_cli" as cli
import "std/result" as result

def example(argv: Array[String]) -> Void
  app = cli.CliApp.new("srv", "1.0.0", "HTTP server")
  app.flag("verbose", "v", "verbose", "Verbose logging")
  app.i64_opt("port", "p", "port", "Listen port", "8080", "SRV_PORT")
  match app.parse(argv)
  when .ok(m)
    if m.is_help()
      puts(m.help_text)
    elsif m.is_version()
      puts(m.version_text)
    else
      _ = m.get_flag("verbose")
      _ = m.get_i64("port")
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
