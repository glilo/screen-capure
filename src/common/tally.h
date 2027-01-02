#pragma once

// Que hace el receptor con nuestra senal, de menos a mas importante.
// El orden importa: el tally general es el mayor de todos.
enum class Tally {
    None,       // nada, o el receptor no lo dice: no significa "fuera del aire"
    Preview,    // en previo
    Program     // en el aire
};
