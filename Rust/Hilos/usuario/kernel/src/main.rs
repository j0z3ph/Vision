use std::thread;
use std::time::Duration;

fn main() {
    // Los hilos en rust funcionan en un modelo 1:1
    // Aqui, le pasamos una funcion lambda (||)
    // En rust, las funciones lambda reciben sus parametros
    // poniendolos entre los pipes (ejem, |a, b| a + b),
    // pero para hilos, se requiere que NO se pasen parametros
    let manejador = thread::spawn(|| {
        for i in 1..=3 {
            println!("Desde hilo de kernel: paso {}", i);
            thread::sleep(Duration::from_millis(500));
        }
    });

    // Espera a que el hilo termine
    manejador.join().unwrap();
    println!("Hilo finalizado.");
}
