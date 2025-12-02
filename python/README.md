# tmc-mesher

Python bindings for the `tmc` marching cubes implementation. Install in editable mode from this directory:

```
pip install -e .
```

Once installed you can extract a surface from any 3-D NumPy array:

```python
import numpy as np
from tmc_mesher import compute_isosurface

volume = np.random.rand(32, 32, 32)
verts, faces = compute_isosurface(volume, iso_value=0.5)
```

See `tmc_mesher/examples/sphere.py` for a more complete usage example.
