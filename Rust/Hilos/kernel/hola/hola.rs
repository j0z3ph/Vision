//! A minimal Rust kernel module.

use kernel::prelude::*;

module! {
    type: HolaModule,
    name: "Hola Rust",
    author: "Progra Avanzada",
    description: "Mi primer modulo de kernel en Rust",
    license: "GPL",
}

struct HolaModule;

impl kernel::Module for HolaModule {
    fn init(_module: &'static ThisModule) -> Result<Self> {
        pr_info!("Hola desde el kernel.\n");
        Ok(HolaModule)
    }
}

impl Drop for HolaModule {
    fn drop(&mut self) {
        pr_info!("Adios desde el kernel.\n");
    }
}