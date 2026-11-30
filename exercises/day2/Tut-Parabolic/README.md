# Tut-Parabolic

Build an inlet boundary condition for a channel. The same dictionary entry, `type parabolicFixedValue;`, creates a scalar condition for temperature and a vector condition for velocity. The driver updates the boundary values and writes five time steps. The internal fields stay at their initial values.

## 1. Run the starter

In an OpenFOAM v2512 shell, start in `Tut-Parabolic/skeleton/` and run:

```sh
(cd src && wmake libso)
(cd applications/TutParabolicFoam && wmake)
(cd test && blockMesh && TutParabolicFoam)
```

Open the `inlet` blocks in `test/5/T` and `test/5/U`. The starter loads the library and selects the boundary condition. Temperature is still uniform at 300 and velocity is zero everywhere on the inlet.

## 2. Complete the three TODOs

Work in `src/parabolicFixedValue/`. The constructors, registration and case dictionaries are supplied.

1. **Compute one magnitude per face.** In `parabolicFixedValueFvPatchField.C`, complete `profile()`. The supplied inlet has 20 faces along its height. Keep `axis 1` to read the y coordinate from each face centre. Find the smallest and largest sampled coordinates with `gMin` and `gMax`. Their average is the midpoint and half their difference is the half-height. For each face compute `r = (y - midpoint)/halfHeight` and return the field of values `Umax*(1 - r*r)`.
2. **Set temperature.** In `parabolicFixedValueFvPatchFields.C`, find the scalar specialization of `updateCoeffs()`. Assign the profile to the patch with `this->operator==(...)`. Here OpenFOAM uses this operator to set the prescribed values.
3. **Set velocity.** In the same file, find the vector specialization. Use each magnitude as the x component of a vector and set the other two components to zero. Assign the resulting vector field to the patch. Both specializations already include the update guard and parent call.

## 3. Run your implementation

From `skeleton/`, rebuild the edited library and run the same case again:

```sh
(cd src && wmake libso)
(cd test && TutParabolicFoam)
```

Open the inlet in `test/5/U` and `test/5/T` again. Each field now lists 20 face values. The height coordinate is y and the flow direction is x.

| Inlet face-centre y | Velocity x component | Temperature |
| --- | ---: | ---: |
| 0.025 and 0.975 | 0 | 0 |
| 0.475 and 0.525 | 0.997229916898 | 349.030470914 |

The two outer samples define the ends of this teaching profile. The middle two samples lie on either side of the peak at y = 0.5. Temperature uses 350 as its peak and velocity uses 1.

The completed code is in `solution/`. To run it after building the starter, change to `solution/`, run `(cd src && wclean)`, then repeat the three commands in step 1. Both versions install the library under the same name.
