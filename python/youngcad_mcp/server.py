from __future__ import annotations

import json
import os
import subprocess
import uuid
import socket
from pathlib import Path
from typing import Optional

from mcp.server.fastmcp import FastMCP


def _default_kernel_path() -> str:
    repository = Path(__file__).resolve().parents[2]
    candidates = (
        repository / "build" / "bin" / "Debug" / "YoungCADKernel.exe",
        repository / "build" / "bin" / "Release" / "YoungCADKernel.exe",
        repository / "build" / "bin" / "YoungCADKernel.exe",
    )
    for candidate in candidates:
        if candidate.exists():
            return str(candidate)
    return str(candidates[0])


KERNEL_EXE = os.environ.get("YOUNGCAD_KERNEL", _default_kernel_path())

mcp = FastMCP("YoungCAD Geometry")
kernel = None
KERNEL_HOST = ("127.0.0.1", 27182)


def _start_kernel() -> socket.socket:
    try:
        connection = socket.create_connection(KERNEL_HOST, timeout=5)
        connection.settimeout(10)
        return connection
    except OSError:
        global kernel
        if kernel is None or kernel.poll() is not None:
            kernel = subprocess.Popen(
                [KERNEL_EXE, "--tcp"],
                stdin=subprocess.DEVNULL,
                stdout=subprocess.DEVNULL,
                stderr=subprocess.DEVNULL,
            )
        connection = socket.create_connection(KERNEL_HOST, timeout=5)
        connection.settimeout(10)
        return connection


def _call(method: str, params: dict) -> dict:
    connection = _start_kernel()
    request_id = str(uuid.uuid4())
    request = {"request_id": request_id, "method": method, **params}
    connection.sendall(
        (json.dumps(request, ensure_ascii=False) + "\n").encode("utf-8")
    )
    chunks = []
    while True:
        chunk = connection.recv(4096)
        if not chunk:
            raise RuntimeError("Geometry kernel closed the connection")
        chunks.append(chunk)
        if b"\n" in chunk:
            break
    connection.close()
    line = b"".join(chunks).split(b"\n", 1)[0]

    response = json.loads(line)
    if not response.get("ok"):
        error = response.get("error", {})
        raise RuntimeError(
            f"{error.get('code', 'KERNEL_ERROR')}: "
            f"{error.get('message', 'Unknown geometry kernel error')}"
        )
    return response


@mcp.tool()
def health() -> dict:
    """Check that the native YoungCAD geometry kernel is available."""
    return _call("health", {})


@mcp.tool()
def create_box(
    name: str = "Box",
    x: float = 0.0,
    y: float = 0.0,
    z: float = 0.0,
    width: float = 10.0,
    depth: float = 10.0,
    height: float = 10.0,
) -> dict:
    """Create a box in the current geometry document."""
    return _call(
        "create_box",
        {
            "name": name,
            "x": x,
            "y": y,
            "z": z,
            "width": width,
            "depth": depth,
            "height": height,
        },
    )


@mcp.tool()
def boolean_cut(target_id: str, tool_id: str) -> dict:
    """Cut the tool geometry from the target geometry."""
    return _call(
        "boolean_cut",
        {"target_id": target_id, "tool_id": tool_id},
    )


@mcp.tool()
def list_objects() -> dict:
    """List geometry objects and their bounding boxes."""
    return _call("list_objects", {})


@mcp.tool()
def get_preview(object_id: Optional[str] = None, deflection: float = 0.1) -> dict:
    """Get a derived triangle mesh for display; this is never the CAD source."""
    if deflection <= 0.0:
        raise ValueError("deflection must be positive")
    return _call(
        "get_preview",
        {
            "object_id": object_id or "",
            "deflection": deflection,
        },
    )


@mcp.tool()
def export_model(
    format: str,
    path: str,
    objects: Optional[list[str]] = None,
    preset: str = "default",
) -> dict:
    """Export geometry using a registered fixed format preset."""
    allowed_formats = {"step_ap242"}
    if format not in allowed_formats:
        raise ValueError(
            f"Unsupported format '{format}'. "
            f"Allowed formats: {sorted(allowed_formats)}"
        )

    output = Path(path).resolve()
    if not output.parent.exists():
        raise ValueError(f"Output directory does not exist: {output.parent}")
    if output.suffix.lower() != ".step" and output.suffix.lower() != ".stp":
        raise ValueError("step_ap242 export requires a .step or .stp extension")

    return _call(
        "export_model",
        {
            "format": format,
            "preset": preset,
            "path": str(output),
            "objects": objects or [],
        },
    )


def main() -> None:
    mcp.run()
