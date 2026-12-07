from xmlrpc.server import SimpleXMLRPCServer

def sumar(a):
    print(f"Calculando {a}...")
    return eval(a)

servidor = SimpleXMLRPCServer(("localhost", 8000))
print("Servidor RPC escuchando en el puerto 8000...")

servidor.register_function(sumar, "sumar")

servidor.serve_forever()
