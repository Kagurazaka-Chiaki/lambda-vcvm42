#!/usr/bin/env python3
# -*- coding: utf-8 -*-

from __future__ import annotations

import os
import shutil
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path


@dataclass(frozen=True)
class RunnerConfig:
    root: Path

    @property
    def evc_candidates(self) -> tuple[Path, ...]:
        return (
            self.root / "build" / "windows-clangcl-llvmcov" / "src" / "evc.exe",
            self.root / "build" / "windows-clangcl-release-static" / "src" / "evc.exe",
            self.root / "build" / "src" / "Release" / "evc.exe",
            self.root / "build" / "src" / "Debug" / "evc.exe",
            self.root / "install" / "windows-clangcl-release-static" / "bin" / "evc.exe",
            self.root / "dist" / "evc" / "bin" / "evc.exe",
        )

    @property
    def jasmin_candidates(self) -> tuple[Path, ...]:
        return (self.root / "third_party" / "jasmin-2.4" / "jasmin.jar",)

    @property
    def runtime_system_candidates(self) -> tuple[Path, ...]:
        return (self.root / "runtime" / "jvm" / "EVC" / "lang" / "System.java",)

    def run_directory(self, source: Path) -> Path:
        return self.root / "build" / "run" / source.stem


class EvcRunner:
    def __init__(self, config: RunnerConfig) -> None:
        self.config = config

    def run(self, argv: list[str]) -> int:
        if self.should_execute_source(argv):
            return self.execute_source(self.resolve_source(argv[0]))
        return self.forward_to_evc(argv if argv else ["--help"])

    def should_execute_source(self, argv: list[str]) -> bool:
        return len(argv) == 1 and not argv[0].startswith("-")

    def resolve_source(self, source_argument: str) -> Path:
        source = Path(source_argument)
        if not source.is_absolute():
            source = self.config.root / source
        return source.resolve()

    def execute_source(self, source: Path) -> int:
        self.validate_source(source)
        work_dir = self.prepare_work_directory(source)
        copied_source = self.copy_source(source, work_dir)
        jasmin_file = copied_source.with_suffix(".j")

        self.compile_to_jasmin(copied_source, work_dir)
        self.require_file(jasmin_file, "expected Jasmin output was not created")
        self.assemble_jasmin(jasmin_file, work_dir)
        self.compile_runtime(work_dir)
        return self.run_generated_class(source.stem, work_dir)

    def forward_to_evc(self, args: list[str]) -> int:
        completed = subprocess.run([str(self.find_evc()), *args], cwd=self.config.root)
        return completed.returncode

    def validate_source(self, source: Path) -> None:
        self.require_file(source, "source file does not exist")
        if source.suffix != ".vc":
            raise SystemExit(f"expected a .vc source file: {source}")

    def prepare_work_directory(self, source: Path) -> Path:
        work_dir = self.config.run_directory(source)
        if work_dir.exists():
            shutil.rmtree(work_dir)
        work_dir.mkdir(parents=True)
        return work_dir

    def copy_source(self, source: Path, work_dir: Path) -> Path:
        copied_source = work_dir / source.name
        shutil.copyfile(source, copied_source)
        return copied_source

    def compile_to_jasmin(self, source: Path, work_dir: Path) -> None:
        self.run_checked([str(self.find_evc()), str(source)], work_dir, "evc compile")

    def assemble_jasmin(self, jasmin_file: Path, work_dir: Path) -> None:
        self.run_checked(
            ["java", "-jar", str(self.find_jasmin_jar()), str(jasmin_file)],
            work_dir,
            "Jasmin assemble",
        )

    def compile_runtime(self, work_dir: Path) -> None:
        self.run_checked(
            ["javac", "-d", str(work_dir), str(self.find_runtime_system())],
            work_dir,
            "javac runtime",
        )

    def run_generated_class(self, class_name: str, work_dir: Path) -> int:
        completed = subprocess.run(["java", "-cp", str(work_dir), class_name], cwd=work_dir)
        return completed.returncode

    def find_evc(self) -> Path:
        return self.find_existing_path(
            "EVC_EXE",
            self.config.evc_candidates,
            "evc.exe not found. Build first with "
            "`cmake --build --preset windows-clangcl-llvmcov`, "
            "or set EVC_EXE to an existing executable.",
        )

    def find_jasmin_jar(self) -> Path:
        return self.find_existing_path(
            "JASMIN_JAR",
            self.config.jasmin_candidates,
            "Jasmin jar not found. Set JASMIN_JAR to an existing path.",
        )

    def find_runtime_system(self) -> Path:
        return self.find_existing_path(
            "EVC_RUNTIME_SYSTEM",
            self.config.runtime_system_candidates,
            "JVM runtime System.java not found. Set EVC_RUNTIME_SYSTEM to an existing path.",
        )

    def find_existing_path(
        self,
        env_name: str,
        candidates: tuple[Path, ...],
        missing_message: str,
    ) -> Path:
        env_path = os.environ.get(env_name)
        if env_path:
            path = self.resolve_config_path(env_path)
            self.require_file(path, f"{env_name} does not exist")
            return path

        for candidate in candidates:
            if candidate.exists():
                return candidate

        raise SystemExit(missing_message)

    def resolve_config_path(self, path_text: str) -> Path:
        path = Path(path_text)
        if not path.is_absolute():
            path = self.config.root / path
        return path

    def require_file(self, path: Path, message: str) -> None:
        if not path.exists():
            raise SystemExit(f"{message}: {path}")

    def run_checked(self, command: list[str], cwd: Path, step: str) -> None:
        completed = subprocess.run(command, cwd=cwd, capture_output=True, text=True)
        if completed.returncode == 0:
            return

        if completed.stdout:
            sys.stdout.write(completed.stdout)
        if completed.stderr:
            sys.stderr.write(completed.stderr)
        raise SystemExit(f"{step} failed with exit code {completed.returncode}")


def main(argv: list[str]) -> int:
    config = RunnerConfig(root=Path(__file__).resolve().parent)
    return EvcRunner(config).run(argv)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
