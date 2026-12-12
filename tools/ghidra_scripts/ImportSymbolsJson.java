// Imports symbols from a JSON file
// @author UsernameFodder
// @category Import

import java.io.BufferedReader;
import java.io.File;
import java.io.IOException;
import java.nio.file.Files;
import java.util.Collections;
import java.util.List;

import com.google.gson.Gson;
import com.google.gson.reflect.TypeToken;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.symbol.SourceType;
import ghidra.util.exception.DuplicateNameException;
import ghidra.program.model.symbol.Namespace;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolTable;

public class ImportSymbolsJson extends GhidraScript {

    private static final String COMMENT_TAG = "=== imported description ===\n";

    private static class SymbolEntry {
        String type;
        String name;
        Object address;
        String description;
        List<String> aliases;

        public List<String> getAliases() {
            return aliases != null ? aliases : Collections.emptyList();
        }
    }

    @Override
    public void run() throws Exception {
        File jsonFile = askFile("Select symbol JSON file", "Import");

        List<SymbolEntry> symbols = loadSymbols(jsonFile);
        for (SymbolEntry symbol : symbols) {
            processSymbol(symbol);
        }
    }

    private List<SymbolEntry> loadSymbols(File file) throws IOException {
        try (BufferedReader reader = Files.newBufferedReader(file.toPath())) {
            Gson gson = new Gson();
            TypeToken<List<SymbolEntry>> symbolListType = new TypeToken<List<SymbolEntry>>() {};
            return gson.fromJson(reader, symbolListType.getType());
        }
    }

    private void processSymbol(SymbolEntry symbol) throws Exception {
        Address address = parseAddress(symbol.address);
        if (address == null) {
            printerr("Skipping symbol with invalid address: " + symbol.name);
            return;
        }

        SymbolTable symbolTable = currentProgram.getSymbolTable(); 

        if ("function".equals(symbol.type)) {
            handleFunction(address, symbol.name);
        } else {
            println("Created primary label " + symbol.name + " at address " + address);
            ParsedName parsed = resolveNamespace(symbol.name);
            Symbol s = symbolTable.createLabel(address, parsed.name, parsed.namespace, SourceType.USER_DEFINED);
            s.setPrimary();
        }

        for (String alias : symbol.getAliases()) {
            println("Created label " + alias + " at address " + address);
            ParsedName parsed = resolveNamespace(symbol.name);
            Symbol s = symbolTable.createLabel(address, parsed.name, parsed.namespace, SourceType.USER_DEFINED);
        }

        if (symbol.description != null && !symbol.description.isEmpty()) {
            updatePlateComment(address, symbol.description);
        }
    }

    private void handleFunction(Address address, String name) throws Exception {
        FunctionManager functionManager = currentProgram.getFunctionManager();
        SymbolTable symbolTable = currentProgram.getSymbolTable();
        Function func = functionManager.getFunctionAt(address);
        ParsedName parsed = resolveNamespace(fullName);

        if (func == null) {
            func = createFunction(address, name);
            if (func != null) {
                func.setParentNamespace(parsed.namespace);
            }
            println("Created function " + name + " at address " + address);
        } else {
            String oldName = func.getName();
            try {
                func.setParentNamespace(parsed.namespace);
                func.setName(name, SourceType.USER_DEFINED);
            } catch (DuplicateNameException e) {
                // This can happen if name already exists, but is not the
                // primary label, which can happen if it was overridden by a
                // different label. In this case, just set it as the primary.
                createLabel(address, name, true);
            }
            println("Renamed function " + oldName + " to " + name + " at address " + address);
        }
    }

    private Address parseAddress(Object addrObj) {
        if (addrObj == null) {
            return null;
        }

        if (addrObj instanceof Number) {
            return toAddr(((Number) addrObj).longValue());
        }

        String addrStr = addrObj.toString().trim();
        if (addrStr.startsWith("0x") || addrStr.startsWith("0X")) {
            return toAddr(Long.parseLong(addrStr.substring(2), 16));
        }
        return toAddr(Long.parseLong(addrStr));
    }

    private void updatePlateComment(Address address, String description) {
        String existingComment = getPlateComment(address);
        String updatedComment;

        if (existingComment == null || existingComment.isEmpty()) {
            updatedComment = COMMENT_TAG + description;
        } else {
            String[] parts = existingComment.split(COMMENT_TAG);
            if (parts.length == 1) {
                // Append description if the comment tag was not found
                updatedComment = parts[0] + "\n\n" + COMMENT_TAG + description;
            } else {
                // Replace old description while preserving the comment prefix
                updatedComment = parts[0] + COMMENT_TAG + description;
            }
        }
        setPlateComment(address, updatedComment);
    }


    private static class ParsedName {
        final Namespace namespace;
        final String name;

        ParsedName(Namespace namespace, String name) {
            this.namespace = namespace;
            this.name = name;
        }
    }

    
    private ParsedName resolveNamespace(String fullName) throws Exception {
        SymbolTable symbolTable = currentProgram.getSymbolTable();
        Namespace currentNs = currentProgram.getGlobalNamespace();

        if (fullName == null || !fullName.contains("::")) {
            return new ParsedName(currentNs, fullName);
        }

        String[] parts = fullName.split("::");
        for (int i = 0; i < parts.length - 1; i++) {
            String nsPart = parts[i];
            if (nsPart.isEmpty()) continue;

            Namespace existing = symbolTable.getNamespace(nsPart, currentNs);
            if (existing != null) {
                currentNs = existing;
            } else {
                currentNs = symbolTable.createNameSpace(currentNs, nsPart, SourceType.USER_DEFINED);
            }
        }
        return new ParsedName(currentNs, parts[parts.length - 1]);
    }
}
