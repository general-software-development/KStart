from pathlib import Path
from cbuild import BuildTarget, compile_cpp, link, CompileFlags
import shutil

app = BuildTarget("init")

@app.forEach("**/*.cpp")
@app.step
async def comp_cpp(file: Path):
    await compile_cpp(file, static=True, shared_library=False, position_independent=True, compFlags=CompileFlags.PedanticWarnings | CompileFlags.ErrorOnAllWarnings)

@app.require(comp_cpp)
@app.forAll("**/*.o")
@app.step
async def link_app(files: list[Path]):
    await link(
        files,
        Path("kstart"),
        static = True,
        shared_library=False,
        position_independent=True
    )

@app.require(link_app)
@app.forAll("build/kstart")
@app.step
async def copy_binary(files: list[Path]):
    final = Path(__file__).parent.parent / "build"
    final.mkdir(exist_ok=True)
    shutil.copy(files[0], final)
