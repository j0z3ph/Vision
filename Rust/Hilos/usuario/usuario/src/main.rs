use tokio::time::{sleep, Duration};

// La siguienten linea inicia el runtime de tokio 
// para habilitar las funciones asincronas (async)
// Es posible configurarlo para multihilo con
// #[tokio::main(flavor = "multi_thread", worker_threads = 4)]
#[tokio::main] 
async fn main() {
    // Crea una tarea ligera en espacio de usuario sin bloquear
    // el hilo principal (tareas asincronas concurrentes, green threads)
    let tarea = tokio::spawn(async {
        for i in 1..=3 {
            println!("Desde tarea de usuario: paso {}", i);
            sleep(Duration::from_millis(500)).await;
        }
    });

    // Espera a que la tarea termine
    tarea.await.unwrap();

    println!("Tarea asincrona terminada.");
}
