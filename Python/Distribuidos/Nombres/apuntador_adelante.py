class Nodo:
    def __init__(self, id_nodo: int):
        self.id = id_nodo
        # Diccionario: {nombre_entidad: siguiente_nodo (None si reside aqui)}
        self.tabla_enrutamiento: dict[str, "Nodo | None"] = {}

    def alojar_entidad(self, entidad: str) -> None:
        self.tabla_enrutamiento[entidad] = None
        print(f"[Inicio] '{entidad}' alojada en Nodo {self.id}")

    def migrar_a(self, entidad: str, destino: "Nodo") -> None:
        if entidad not in self.tabla_enrutamiento or self.tabla_enrutamiento[entidad] is not None:
            print(f"[Error] Nodo {self.id} no posee '{entidad}' para migrarla.")
            return

        # Deja el apuntador hacia adelante y transfiere la entidad
        self.tabla_enrutamiento[entidad] = destino
        destino.tabla_enrutamiento[entidad] = None
        print(f"[Migracion] '{entidad}' movida: Nodo {self.id} -> Nodo {destino.id}")

    def resolver(self, entidad: str, acortar_ruta: bool = True) -> "Nodo | None":
        print(f"\n[Busqueda] Buscando '{entidad}' desde Nodo {self.id}:")
        actual = self
        saltos = 0
        nodos_intermedios: list[Nodo] = []

        while True:
            if entidad not in actual.tabla_enrutamiento:
                print(f"  -> [Fallo] Cadena rota en Nodo {actual.id}. Entidad no encontrada.")
                return None

            siguiente = actual.tabla_enrutamiento[entidad]

            # Si es None, la entidad reside en este nodo
            if siguiente is None:
                print(f"  -> [Exito] '{entidad}' encontrada en Nodo {actual.id} (Saltos: {saltos})")
                break

            saltos += 1
            print(f"  -> Salto {saltos}: Nodo {actual.id} redirige a Nodo {siguiente.id}")
            nodos_intermedios.append(actual)
            actual = siguiente

        # Acortamiento de ruta 
        if acortar_ruta and saltos > 1:
            for nodo in nodos_intermedios:
                if nodo.tabla_enrutamiento[entidad] != actual:
                    nodo.tabla_enrutamiento[entidad] = actual
                    print(f"[Optimizacion] Nodo {nodo.id} ahora apunta directamente a Nodo {actual.id}")

        return actual


if __name__ == "__main__":
    # 5 nodos
    nodos = [Nodo(i) for i in range(5)]

    # Crear entidad en Nodo 0
    nodos[0].alojar_entidad("DB_Server")

    # Cadena de migraciones: 0 -> 1 -> 3 -> 4
    nodos[0].migrar_a("DB_Server", nodos[1])
    nodos[1].migrar_a("DB_Server", nodos[3])
    nodos[3].migrar_a("DB_Server", nodos[4])

    # Primera busqueda desde Nodo 0 (recorre 3 saltos y acorta toda la cadena)
    nodos[0].resolver("DB_Server", acortar_ruta=True)

    # Segunda busqueda desde Nodo 0 (solo 1 salto)
    nodos[0].resolver("DB_Server", acortar_ruta=True)

    # Busqueda desde un nodo intermedio
    nodos[1].resolver("DB_Server", acortar_ruta=True)
