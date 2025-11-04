# Custom version of Simgrid for the VILAGIL project

This repository is based in the official [Simgrid](simgrid.org) code, with only a modification in the Vivaldi network model.

Suppose two hosts h1 (with coordinates x1,y1,z1) and h2 (with coordinates x2,y2,z2) that are in the same Z plane.

When computing the network latency, we disconsider the z1 and z2 values (as they are in the same plane), different from the original [Vivaldi network model](https://simgrid.org/doc/latest/Platform_routing.html#vivaldi) in Simgrid that adds the two z1 and z2 values in the latency :  (sqrt( (x1-x1)² + (y1-y2)² ) + z1 + z2).