using GLMakie
using CSV
theme(:dark)
set_theme!(theme_dark(), Axis3 = (gridcolor = :red, gridwidth = 2))

println("Program init success")

#csvData = Matrix(CSV.File("vecCalcExport.csv", header = true))


startPos = [(0,0,0),(5,3,1)]
components = [(5,3,1),(3,2,-5)]

fig = arrows3d(startPos, components, shaftradius = .015, tipradius = .05, tiplength = .2, color = :blue)
display(fig)

#= plots 
x, y, z = [0],[0],[0]
u, v, w = [5],[5],[5]

p = quiver(x,y,z, quiver = (u,v,w), color = :blue)
gui(p) =#

print("press enter to close plot")
readline()